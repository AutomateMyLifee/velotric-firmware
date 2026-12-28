"""Build SWDP probe-A firmware: hook case-0x17 (speed event) BL@0x0801a9d6
(FUN_0801ee08 -> FUN_080165b8 cave). The cave draws a grid of candidate unit
strips + digit-set samples at known coords, then calls FUN_0801ee08 and returns.
Cave = body of unreferenced FUN_080165b8 (232 bytes, 0x080165b8).

Layout drawn (firmware coords, unrotated assumption):
  x=5:   y=5,30,55,80,105,130  -> strips 0xd9, 0xda(KM/H), 0xd7, 0xdb, 0xdf, 0xb0 (78x22)
  x=90:  y=5(0xd6 48x10), 25(0xde 56x19), 50(0x123 '-'), 80(0x1e9 d3), 100(0x1f4 d3)
  x=170: y=5(0x20e 23x47 d3), 60(0x219 24x36 d3), 105(0x49 11x15 d3)
Photo of the result identifies: orientation, W-strip, digit sets, hook validity.
"""
import struct, sys

SRC = 'bin/tempo_r01/SWDP-DT-R01-1-V040.bin'
DST = 'bin/tempo_r01/SWDP-DT-R01-1-V040-probeA.bin'
BASE = 0x08000000

ICON_DRAW = 0x0801f290
WIDGET_RESET = 0x0801ee08
CAVE = 0x080165b8          # entry of FUN_080165b8 (its 232-byte body = our cave)
HOOK = 0x0801a9d6          # 4-byte BL (to 0801ee08) inside case 0x17
CAVE_END = CAVE + 232

def mov_imm(rd, imm):
    assert 0 <= imm <= 255
    return bytes([imm, 0x20 | rd])

def movw(rd, imm):
    assert 0 <= imm <= 0xFFFF
    hw1 = 0xF240 | ((imm >> 12) & 0xF) | (((imm >> 11) & 1) << 10)
    hw2 = (((imm >> 8) & 7) << 12) | (rd << 8) | (imm & 0xFF)
    return struct.pack('<HH', hw1, hw2)

def mov_r2(icon):
    return mov_imm(2, icon) if icon <= 0xFF else movw(2, icon)

def bl(src_addr, dst_addr):
    off = dst_addr - (src_addr + 4)
    assert off % 2 == 0 and -(1 << 24) <= off < (1 << 24)
    imm24 = (off >> 1) & 0xFFFFFF          # 24-bit two's complement
    S = (imm24 >> 23) & 1
    I1 = (imm24 >> 22) & 1
    I2 = (imm24 >> 21) & 1
    imm10 = (imm24 >> 11) & 0x3FF
    imm11 = imm24 & 0x7FF
    J1 = I1 ^ (1 - S)
    J2 = I2 ^ (1 - S)
    hw1 = 0xF000 | (S << 10) | imm10
    hw2 = 0xC000 | (J1 << 13) | 0x1000 | (J2 << 11) | imm11
    return struct.pack('<HH', hw1, hw2)

def draw(addr, x, y, icon):
    """icon draw: mov r0,x; mov r1,y; [movw] r2,icon; movs r3,#0; bl 0x801f290"""
    code = mov_imm(0, x) + mov_imm(1, y) + mov_r2(icon) + bytes([0x00, 0x23])
    code += bl(addr + len(code) + 4 - 4, ICON_DRAW)  # bl at current end
    # recompute: bl occupies its own address
    return code

# --- assemble cave ---
code = b''
code += struct.pack('<H', 0xB5F0)          # push {r4-r7, lr}
probes = [
    (5,   5, 0xd9), (5,  30, 0xda), (5,  55, 0xd7), (5,   80, 0xdb),
    (5, 105, 0xdf), (5, 130, 0xb0),
    (90,  5, 0xd6), (90, 25, 0xde), (90, 50, 0x123), (90, 80, 0x1e9),
    (90, 100, 0x1f4),
    (170, 5, 0x20e), (170, 60, 0x219), (170, 105, 0x49),
]
for x, y, icon in probes:
    a = CAVE + len(code)
    c = mov_imm(0, x) + mov_imm(1, y) + mov_r2(icon) + bytes([0x00, 0x23])
    c += bl(a + len(c), ICON_DRAW)
    code += c
# tail: bl 0x801ee08 ; pop {r4-r7, pc}
a = CAVE + len(code)
code += bl(a, WIDGET_RESET)
code += struct.pack('<H', 0xBDF0)          # pop {r4-r7, pc}

assert len(code) <= 232, 'cave overflow: %d' % len(code)
print('cave size: %d bytes (limit 232)' % len(code))

# --- patch image ---
d = bytearray(open(SRC, 'rb').read())
# sanity: original BL at HOOK points to WIDGET_RESET
orig = bytes(d[HOOK - BASE:HOOK - BASE + 4])
oh1, oh2 = struct.unpack('<HH', orig)
oimm = (((oh1 & 0x7FF) << 11) | (oh2 & 0x7FF)) << 1
otarget = (HOOK + 4 + (oimm if oimm < (1 << 22) else oimm - (1 << 23)))
print('original BL@%#x -> %#x' % (HOOK, otarget))
assert otarget == WIDGET_RESET, 'unexpected original BL target!'

d[CAVE - BASE:CAVE - BASE + len(code)] = code
d[HOOK - BASE:HOOK - BASE + 4] = bl(HOOK, CAVE)
open(DST, 'wb').write(bytes(d))
print('wrote', DST)

# --- verify by disasm ---
import capstone
md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB)
pos = 0
print('--- cave disasm ---')
while pos < len(code):
    got = False
    for ins in md.disasm(bytes(code[pos:]), CAVE + pos):
        print('  %#x  %-8s %s' % (ins.address, ins.mnemonic, ins.op_str))
        pos += ins.size
        got = True
    if not got:
        print('  BAD at %#x: %s' % (CAVE + pos, code[pos:pos+4].hex()))
        break
ins = next(md.disasm(bytes(d[HOOK-BASE:HOOK-BASE+4]), HOOK))
print('--- hook ---')
print('  %#x  %-8s %s' % (ins.address, ins.mnemonic, ins.op_str))

"""Probe-C: corner-mark orientation + hook test, cave in the verified-free gap.

Cave: file 0x2E80A..0x2E84A (zero gap after icon metadata tables; confirmed
unreferenced by all 4790 literal-pool sites + raw word scan). Flash addr =
file + 0x7EE8 = 0x080368F2 (even ✓).

Code: on every case-0x17 (speed update) event, draw digit '3' (icon 0x85,
12x13) at the four fw corners (8,4) (8,150) (250,4) (250,150), then call the
original FUN_0801ee08 and return. Corner strips are static on the main page
(top bar / page-dot strip) so marks persist; their physical position fixes
orientation; their presence proves the hook fires while riding.

56 bytes of code; hook = BL@0x0801a9d6 -> cave (was -> 0x801ee08).
"""
import struct

SRC = 'bin/tempo_r01/SWDP-DT-R01-1-V040.bin'
DST = 'bin/tempo_r01/SWDP-DT-R01-1-V040-probeC.bin'
BASE = 0x08000000
SHIFT = 0x7EE8

CAVE_FILE = 0x2E80A
CAVE = BASE + CAVE_FILE + SHIFT          # 0x080368F2
CAVE_LIMIT = 0x2E84A                      # file end of free gap

ICON_DRAW = 0x0801f290
WIDGET_RESET = 0x0801ee08
HOOK = 0x0801a9d6
MARK_ICON = 0x85                          # 0x82 + 3  -> digit '3', 12x13

def mov_imm(rd, imm):
    assert 0 <= imm <= 255
    return bytes([imm, 0x20 | rd])

def bl(src_addr, dst_addr):
    off = dst_addr - (src_addr + 4)
    assert off % 2 == 0 and -(1 << 24) <= off < (1 << 24)
    imm24 = (off >> 1) & 0xFFFFFF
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

code = struct.pack('<H', 0xB5F0)          # push {r4-r7, lr}
for x, y in ((8, 4), (8, 150), (250, 4), (250, 150)):
    a = CAVE + len(code)
    c = mov_imm(0, x) + mov_imm(1, y) + mov_imm(2, MARK_ICON) + bytes([0, 0x23])
    c += bl(a + len(c), ICON_DRAW)
    code += c
a = CAVE + len(code)
code += bl(a, WIDGET_RESET)
code += struct.pack('<H', 0xBDF0)          # pop {r4-r7, pc}
assert len(code) <= CAVE_LIMIT - CAVE_FILE, 'overflow: %d' % len(code)
print('cave size: %d bytes at flash %#x (file %#x)' % (len(code), CAVE, CAVE_FILE))

d = bytearray(open(SRC, 'rb').read())
assert set(d[CAVE_FILE:CAVE_FILE + len(code)]) == {0}, 'gap not empty!'
d[CAVE_FILE:CAVE_FILE + len(code)] = code
d[HOOK - BASE:HOOK - BASE + 4] = bl(HOOK, CAVE)
open(DST, 'wb').write(bytes(d))

import capstone
md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB)
print('--- cave ---')
for ins in md.disasm(bytes(code), CAVE):
    print('  %#x  %-8s %s' % (ins.address, ins.mnemonic, ins.op_str))
ins = next(md.disasm(bytes(d[HOOK-BASE:HOOK-BASE+4]), HOOK))
print('--- hook ---')
print('  %#x  %-8s %s' % (ins.address, ins.mnemonic, ins.op_str))
assert hex(CAVE) in ins.op_str
print('wrote', DST)

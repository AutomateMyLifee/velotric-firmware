"""Probe-B: pure BL redirect, no code overwritten anywhere.

SWDP case-0x17 (speed update) BL@0x0801a9d6 (was -> FUN_0801ee08 widget reset)
-> now -> FUN_080165b8 (power-page 4-digit renderer, UNMODIFIED).

Effect while riding: on every speed event the bike draws its 4-digit
pattern (leading zeros erased) + indicator icon (0x63 for nonzero value,
0x6e for zero) at firmware coords x=190-238, y=97 and (231,63) — directly
into the current screen's framebuffer.

From where those marks appear physically we learn:
  - panel orientation (fw vs physical mapping)
  - the exact digit-font look at the mod's target size
  - what the power-page indicator glyph is (W candidate)
  - that the hook site is safe and persistent
Costs: case-0x17 loses its widget-table reset (harmless; other events
also reset it) and the value drawn is the event code, not watts.
"""
import struct

SRC = 'bin/tempo_r01/SWDP-DT-R01-1-V040.bin'
DST = 'bin/tempo_r01/SWDP-DT-R01-1-V040-probeB.bin'
BASE = 0x08000000
HOOK = 0x0801a9d6
POWER_PAGE_DRAW = 0x080165b8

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

d = bytearray(open(SRC, 'rb').read())
d[HOOK - BASE:HOOK - BASE + 4] = bl(HOOK, POWER_PAGE_DRAW)
open(DST, 'wb').write(bytes(d))

import capstone
md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB)
ins = next(md.disasm(bytes(d[HOOK-BASE:HOOK-BASE+4]), HOOK))
print('patched %#x: %-4s %s' % (ins.address, ins.mnemonic, ins.op_str))
assert '0x80165b8' in ins.op_str
assert bytes(d) != open(SRC, 'rb').read()
print('wrote', DST, '- 4 bytes differ from stock')

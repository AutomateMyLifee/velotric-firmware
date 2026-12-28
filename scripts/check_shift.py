"""Verify the +0x7EE8-shifted icon tables and find the file/flash boundary.
Also test whether the shift applies to the whole data region."""
import struct

d = open('/home/hermes/projects/velotric-firmware/bin/tempo_r01/SWDP-DT-R01-1-V040.bin', 'rb').read()
S = 0x7EE8

def dump_region(fo, n, per=8, fmt='u32'):
    print('--- file %#x (flash %#x):' % (fo, 0x08000000 + fo + S))
    for i in range(0, n, per):
        if fmt == 'u32':
            vals = [struct.unpack_from('<I', d, fo + i + j * 4)[0] for j in range(per)]
            print('%06x: %s' % (fo + i, ' '.join('%08x' % v for v in vals)))
        else:
            vals = [struct.unpack_from('<H', d, fo + i + j * 2)[0] for j in range(per)]
            print('%06x: %s' % (fo + i, ' '.join('%5d' % v for v in vals)))

# addr table candidate
dump_region(0x2C2C4, 64)
# widths candidate (right after addr table under shift)
dump_region(0x2D208, 32, fmt='u16')
# heights
dump_region(0x2D9AA, 32, fmt='u16')
# icon 0xda entries under shift
i = 0xda
print('icon 0xda: addr=%#x w=%d h=%d' % (
    struct.unpack_from('<I', d, 0x2C2C4 + i * 4)[0],
    struct.unpack_from('<H', d, 0x2D208 + i * 2)[0],
    struct.unpack_from('<H', d, 0x2D9AA + i * 2)[0]))
print('icon 0x1: addr=%#x w=%d h=%d' % (
    struct.unpack_from('<I', d, 0x2C2C4 + 4)[0],
    struct.unpack_from('<H', d, 0x2D208 + 2)[0],
    struct.unpack_from('<H', d, 0x2D9AA + 2)[0]))

# Boundary hunt: compare a known string under both mappings.
# "Auto Power Off" at file 0x3D0B0 (strings scan). Under shift S, flash 0x803D0B0 = file 0x351C8.
print('at 0x351C8:', d[0x351C8:0x351D8])
print('at 0x3D0B0:', d[0x3D0B0:0x3D0C0])

# Find where flash runs ahead: look for the 0x7EE8-byte 'extra' region.
# The strings "ADVANCED SETTINGS" etc. were at 0x113C0-0x16C00 (no shift, code-adjacent).
# Check a string in the 0x24000+ region: find one and see which offset makes sense.
import re
m = re.search(rb'Est\. ChargingTime', d)
print('Est. ChargingTime at file', hex(m.start()) if m else None)
m = re.search(rb'VERSION INFO', d)
print('VERSION INFO at file', hex(m.start()) if m else None)

"""Regenerate icon metadata table using the CORRECT (+0x7EE8-shifted) region:
addr table @ file 0x2C2C4, widths @ 0x2D208, heights @ 0x2D9AA."""
import struct

d = open('/home/hermes/projects/velotric-firmware/bin/tempo_r01/SWDP-DT-R01-1-V040.bin', 'rb').read()
OUT = '/home/hermes/projects/velotric-firmware/ghidra_out'
A, W, H = 0x2C2C4, 0x2D208, 0x2D9AA

rows = []
for i in range(977):
    a = struct.unpack_from('<I', d, A + i * 4)[0]
    w = struct.unpack_from('<H', d, W + i * 2)[0]
    h = struct.unpack_from('<H', d, H + i * 2)[0]
    rows.append((i, a, w, h))
open(OUT + '/icon_table.txt', 'w').write('\n'.join('%d %#x %d %d' % r for r in rows))

print('font digits 0x82-0x8b (130-139), 0x8c=: 0x8d=. 0x122=- 0x83=blank:')
for i in list(range(0x82, 0x8e)) + [0x122, 0x83]:
    print('  %#x: off=%#x %dx%d' % (i, rows[i][1], rows[i][2], rows[i][3]))
print('unit icons:')
for i in [0x60, 0x61, 0x62, 0x80, 0xb0, 0xd4, 0xd5, 0xd6, 0xd7, 0xd9, 0xda, 0xdb, 0xde, 0xdf, 0x63, 0x6e]:
    print('  %#x: off=%#x %dx%d' % (i, rows[i][1], rows[i][2], rows[i][3]))
print(' 080165b8 indicator icons 0x63/0x6e:', rows[0x63], rows[0x6e])

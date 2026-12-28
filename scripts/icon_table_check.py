"""Dump raw regions of the icon metadata tables + rescan with capstone."""
import struct

d = open('/home/hermes/projects/velotric-firmware/bin/tempo_r01/SWDP-DT-R01-1-V040.bin', 'rb').read()
OUT = '/home/hermes/projects/velotric-firmware/ghidra_out'

def hexdump(fo, n):
    for i in range(0, n, 16):
        row = d[fo+i:fo+i+16]
        print('%06x  %s  %s' % (fo+i, ' '.join('%02x'%b for b in row),
              ''.join(chr(b) if 32 <= b < 127 else '.' for b in row)))

print('--- addr table @ 0x341ac (first 6 entries)')
hexdump(0x341ac, 48)
print('--- w table @ 0x35892')
hexdump(0x35892, 32)
print('--- h table @ 0x350f0')
hexdump(0x350f0, 32)

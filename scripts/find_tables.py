"""Locate the real icon metadata tables by content signature: 977-entry runs of
plausible u16 widths (2..400) / heights, and u32 addr-tables with consistent magnitude.
Compare their file offsets to the expected flash addresses to derive the data-region shift."""
import struct

d = open('/home/hermes/projects/velotric-firmware/bin/tempo_r01/SWDP-DT-R01-1-V040.bin', 'rb').read()
n = len(d)

def plausible_u16_run(fo, count, lo, hi):
    for i in range(count):
        v = struct.unpack_from('<H', d, fo + i * 2)[0]
        if not (lo <= v <= hi):
            return i
    return count

best_w = []
best_h = []
for fo in range(0x3C, n - 977 * 2, 2):
    r = plausible_u16_run(fo, 977, 3, 400)
    if r > 800:
        best_w.append((fo, r))
print('width-table candidates (>=800 plausible of 977):', best_w[:8])

for fo in range(0x3C, n - 977 * 2, 2):
    r = plausible_u16_run(fo, 977, 3, 200)
    if r > 800:
        best_h.append((fo, r))
print('height-table candidates:', best_h[:8])

# u32 addr table: 977 entries, all either < 0x400000 (SWUI offset) or in 0x080xxxxx range
def plausible_addr_run(fo, count):
    for i in range(count):
        v = struct.unpack_from('<I', d, fo + i * 4)[0]
        if not (v < 0x400000):
            return i
    return count
best_a = []
for fo in range(0x3C, n - 977 * 4, 4):
    r = plausible_addr_run(fo, 977)
    if r > 700:
        best_a.append((fo, r))
print('addr-table candidates (<0x400000 entries):', best_a[:8])

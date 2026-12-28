"""Find the element-dispatch table: search for base-relative offsets (0x0001xxxx),
u16 pairs, and u32 halves of the 12 element addresses."""
import struct

d = open('/home/hermes/projects/velotric-firmware/bin/tempo_r01/SWDP-DT-R01-1-V040.bin', 'rb').read()
elements = [0x08016aa0, 0x08016bd4, 0x08016c88, 0x08016d24, 0x08016de0,
            0x08016ea8, 0x080171a8, 0x08017270, 0x0801732c, 0x08017498,
            0x080175c8, 0x080163cc]
offs = set(e - 0x08000000 for e in elements)
offs |= set(e - 0x08000000 + 1 for e in elements)  # thumb variants

hits = {o: [] for o in offs}
n = len(d)
for fo in range(0, n - 3, 2):
    w = struct.unpack_from('<I', d, fo)[0]
    if w in hits:
        hits[w].append(fo)
for w in sorted(hits):
    if hits[w]:
        print('u32 %#x at' % w, [hex(x) for x in hits[w]][:8])

# u16 pair search: element offset 0x163cc -> hi=0x0001 lo=0x63cc? LE u32 of 0x000163cc = cc 63 01 00
# so look for halfword sequence (0x63cc? no). Try: adjacent u16s (0x163cc = >0xFFFF so must be u32).
# Also try: maybe dispatch stores 0x0000163cc*2? or index-based into a jump table of DIFFS from a base fn
# Alternative: search for words w such that w = element - k for a COMMON k (e.g. table of offsets from 0x08016000)
for k in (0x08016000, 0x08016001, 0x080163cc & ~0xFF, 0x08000000):
    targets = set(e - k for e in elements if 0 < e - k < 0x100000)
    found = {t: [] for t in targets}
    for fo in range(0, n - 3, 4):
        w = struct.unpack_from('<I', d, fo)[0]
        if w in found:
            found[w].append(fo)
    tot = sum(1 for t in found if found[t])
    if tot >= 4:
        print('BASE %#x: %d/%d found:' % (k, tot, len(targets)))
        for t in sorted(found):
            if found[t]:
                print('  +%#x at %s' % (t, [hex(x) for x in found[t]][:4]))

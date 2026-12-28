# PyGhidra: (1) find the registration table containing the 12 element-updater
# addresses (they have no direct callers => registered via function pointers);
# (2) extract icon metadata tables; (3) list icon ids used at all 393 sites.
from java.io import File
import struct

OUT = '/home/hermes/projects/velotric-firmware/ghidra_out'
File(OUT).mkdirs()
fm = currentProgram.getFunctionManager()
af = currentProgram.getAddressFactory().getDefaultAddressSpace()
refmgr = currentProgram.getReferenceManager()
mem = currentProgram.getMemory()

def read_bytes(addr, n):
    ba = bytearray()
    a = addr
    left = n
    while left > 0:
        chunk = mem.getBlock(a)
        if chunk is None:
            break
        end = chunk.getEnd()
        take = min(left, int(end.subtract(a)) + 1)
        jb = bytearray(take)
        chunk.getBytes(a, jb)
        ba += jb
        left -= take
        a = end.add(1)
    return bytes(ba)

def u32(addr):
    b = read_bytes(addr, 4)
    return struct.unpack('<I', b)[0] if len(b) == 4 else None

elements = [0x08016aa0, 0x08016bd4, 0x08016c88, 0x08016d24, 0x08016de0,
            0x08016ea8, 0x080171a8, 0x08017270, 0x0801732c, 0x08017498,
            0x080175c8, 0x080163cc]

# (1) search the whole image for 4-byte words equal to element|1 or element
img = read_bytes(af.getAddress(0x08000000), 0x3DA00)
print('image read:', len(img))
word_hits = {}
for fo in range(0, len(img) - 3, 2):
    w = struct.unpack_from('<I', img, fo)[0]
    if w in elements or w - 1 in elements:
        word_hits.setdefault(w & ~1, []).append(0x08000000 + fo)

with open(OUT + '/reg_table_hits.txt', 'w') as f:
    for a, offs in sorted(word_hits.items()):
        f.write('%s: %s\n' % (hex(a), [hex(o) for o in offs]))
print('reg table hits:', {hex(k): len(v) for k, v in word_hits.items()})

# dump the densest cluster region (probably the registration table)
if word_hits:
    all_offs = sorted(o for v in word_hits.values() for o in v)
    start = all_offs[0] & ~3
    end = all_offs[-1] + 4
    region = read_bytes(af.getAddress(start), end - start)
    words = [struct.unpack_from('<I', region, i)[0] for i in range(0, len(region), 4)]
    with open(OUT + '/reg_table_dump.txt', 'w') as f:
        f.write('region %s..%s\n' % (hex(start), hex(end)))
        for i, w in enumerate(words):
            tag = ''
            if w & ~1 in elements:
                tag = ' <-- element updater'
            f.write('%s: %08x%s\n' % (hex(start + i * 4), w, tag))
    print('reg table region', hex(start), hex(end))

# (2) icon metadata tables: DAT_0801f394 (addr tbl), DAT_0801f3a0 (w), DAT_0801f39c (h)
ptr_addr = u32(af.getAddress(0x0801f394))
w_ptr = u32(af.getAddress(0x0801f3a0))
h_ptr = u32(af.getAddress(0x0801f39c))
print('icon addr table @', hex(ptr_addr) if ptr_addr else None,
      'w @', hex(w_ptr) if w_ptr else None, 'h @', hex(h_ptr) if h_ptr else None)
if ptr_addr and w_ptr and h_ptr:
    addrs = read_bytes(af.getAddress(ptr_addr), 977 * 4)
    ws = read_bytes(af.getAddress(w_ptr), 977 * 2)
    hs = read_bytes(af.getAddress(h_ptr), 977 * 2)
    with open(OUT + '/icon_table.txt', 'w') as f:
        for i in range(977):
            a = struct.unpack_from('<I', addrs, i * 4)[0]
            w = struct.unpack_from('<H', ws, i * 2)[0]
            h = struct.unpack_from('<H', hs, i * 2)[0]
            f.write('%d %#x %d %d\n' % (i, a, w, h))
    print('icon table dumped, 977 entries')

# (3) icon ids at all FUN_0801f290 call sites (immediate in r2)
listing = currentProgram.getListing()
ids = {}
for ref in refmgr.getReferencesTo(af.getAddress(0x0801f290)):
    fa = ref.getFromAddress()
    ins = listing.getInstructionAt(fa)
    if ins is None:
        continue
    # walk back a few instructions looking for MOV r2, #imm or MOVT/MOVW pair
    cur = ins
    imm = None
    for _ in range(8):
        cur = listing.getInstructionBefore(cur.getAddress())
        if cur is None:
            break
        txt = cur.toString()
        if 'r2' in txt and ('#' in txt or '0x' in txt):
            import re as _re
            m = _re.search(r'(?:mov|movs|movw)[^,]*r2[^#]*#(?:0x)?([0-9a-fA-F]+)', txt)
            if m:
                imm = int(m.group(1), 16) if '0x' in m.group(0) else int(m.group(1))
                break
    if imm is not None:
        ids[imm] = ids.get(imm, 0) + 1
with open(OUT + '/icon_ids_used.txt', 'w') as f:
    for k in sorted(ids):
        f.write('%#x %d\n' % (k, ids[k]))
print('distinct icon ids found at call sites:', len(ids))

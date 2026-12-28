"""Parse icon metadata tables + hunt MOVW/MOVT references to the 12 element
updaters, directly from the raw V040 image (mapping A: file offset == flash - 0x08000000)."""
import struct

d = open('/home/hermes/projects/velotric-firmware/bin/tempo_r01/SWDP-DT-R01-1-V040.bin', 'rb').read()
OUT = '/home/hermes/projects/velotric-firmware/ghidra_out'

def u32f(fo): return struct.unpack_from('<I', d, fo)[0]
def u16f(fo): return struct.unpack_from('<H', d, fo)[0]

p_addr = u32f(0x1f394); p_w = u32f(0x1f3a0); p_h = u32f(0x1f39c)
print('icon addr-table ptr:', hex(p_addr), 'w:', hex(p_w), 'h:', hex(p_h))
fo_a = p_addr - 0x08000000; fo_w = p_w - 0x08000000; fo_h = p_h - 0x08000000
rows = []
for i in range(977):
    a = u32f(fo_a + i * 4); w = u16f(fo_w + i * 2); h = u16f(fo_h + i * 2)
    rows.append((i, a, w, h))
open(OUT + '/icon_table.txt', 'w').write('\n'.join('%d %#x %d %d' % r for r in rows))
print('icon 0xda:', rows[0xda])
print('icon 0:', rows[0], 'icon 5:', rows[5], 'icon 100:', rows[100])

used = sorted(set(int(x.split()[0], 16) for x in open(OUT + '/icon_ids_used.txt')))
print('distinct used ids:', len(used), [hex(x) for x in used[:40]])

# MOVW/MOVT scan for the element updater addresses across the whole image
import capstone
md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB)
elements = [0x08016aa0, 0x08016bd4, 0x08016c88, 0x08016d24, 0x08016de0,
            0x08016ea8, 0x080171a8, 0x08017270, 0x0801732c, 0x08017498,
            0x080175c8, 0x080163cc]
elemset = set(elements)
hits = []
for ins in md.disasm(d[0x8000:0x11300], 0x08008000):
    pass  # placeholder; full scan below over code regions

# scan everything that disassembles coherently: walk with resync on BAD
def scan(start, end):
    res = []
    last_movw = {}
    code = d[start:end]
    for ins in md.disasm(code, 0x08000000 + start):
        m = ins.mnemonic
        if m in ('movw', 'ldr.w'):
            parts = ins.op_str.split(', ')
            if len(parts) == 2 and parts[1].startswith('#0x'):
                try:
                    last_movw[parts[0]] = (int(parts[1][3:], 16), ins.address)
                except ValueError:
                    pass
        elif m == 'movt':
            parts = ins.op_str.split(', ')
            if len(parts) == 2 and parts[0] in last_movw and parts[1].startswith('#0x'):
                lo, addr = last_movw.pop(parts[0])
                try:
                    hi = int(parts[1][3:], 16)
                except ValueError:
                    continue
                val = (hi << 16) | lo
                if val in elemset:
                    res.append((ins.address, val))
    return res

hits = scan(0x3C, len(d))
print('movw/movt refs to elements:', [(hex(a), hex(v)) for a, v in hits])

# also search for BL instructions: direct calls we may have missed (word-aligned branch encodings)
# compute BL targets for every halfword pair in code region and compare
calls = []
for fo in range(0x3C, len(d) - 4, 2):
    hw1 = u16f(fo)
    if (hw1 & 0xF800) != 0xF000:  # BL prefix
        continue
    hw2 = u16f(fo + 2)
    if (hw2 & 0xF800) != 0xF800:
        continue
    off = ((hw1 & 0x7FF) << 12) | ((hw2 & 0x7FF) << 1)
    if off & 0x400000:
        off -= 0x800000
    target = 0x08000000 + fo + 4 + off
    if target in elemset:
        calls.append((0x08000000 + fo, target))
print('direct BL calls to elements:', len(calls))
open(OUT + '/element_calls.txt', 'w').write(
    '\n'.join('%#x -> %#x' % c for c in calls))

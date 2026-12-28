# PyGhidra: decompile the blit/clear/glyph primitives and every caller of the
# icon blit (FUN_0801f290); summarize icon ids per caller function.
from java.io import File
import re

OUT = '/home/hermes/projects/velotric-firmware/ghidra_out'
File(OUT).mkdirs()
fm = currentProgram.getFunctionManager()
af = currentProgram.getAddressFactory().getDefaultAddressSpace()
refmgr = currentProgram.getReferenceManager()
listing = currentProgram.getListing()

from ghidra.app.decompiler import DecompInterface
di = DecompInterface()
di.openProgram(currentProgram)

def dec(fn, timeout=300):
    d = di.decompileFunction(fn, timeout, monitor)
    return d.getDecompiledFunction().getC() if d.decompileCompleted() else None

# primitives
for name, a in (('blit_0801f4d4', 0x0801f4d4), ('glyphdraw_0801f604', 0x0801f604),
                ('clear_0801f248', 0x0801f248), ('glyphadv_0801f5a0', 0x0801f5a0),
                ('draw_0801f3a4', 0x0801f3a4)):
    fn = fm.getFunctionAt(af.getAddress(a))
    if fn:
        c = dec(fn)
        if c:
            open(OUT + '/' + name + '.c', 'w').write(c)

# every caller of icon blit
callers = {}
for ref in refmgr.getReferencesTo(af.getAddress(0x0801f290)):
    f = fm.getFunctionContaining(ref.getFromAddress())
    if f is not None:
        callers[str(f.getEntryPoint())] = f
print('icon-blit caller functions:', len(callers))

summary = []
for ep, f in sorted(callers.items()):
    c = dec(f, 400)
    if c is None:
        continue
    open(OUT + '/iconcaller_%s.c' % ep, 'w').write('// %s @ %s\n' % (f.getName(), ep) + c)
    ids = sorted(set(int(x, 0) for x in re.findall(r'FUN_0801f290\([^,]+,[^,]+,(0x[0-9a-fA-F]+|\d+)', c)))
    n_draw = len(re.findall(r'FUN_0801f290\(', c))
    summary.append((ep, f.getName(), len(ids), n_draw, [hex(i) for i in ids[:24]]))

with open(OUT + '/icon_summary.txt', 'w') as fh:
    for ep, name, ni, nd, ids in summary:
        fh.write('%s %s distinct=%d calls=%d ids=%s\n' % (ep, name, ni, nd, ','.join(ids)))
print('decompiled + summarized', len(summary))

# neighbors of the 12 element functions (screen code region)
elements = [0x080163cc, 0x08016aa0, 0x08016bd4, 0x08016c88, 0x08016d24, 0x08016de0,
            0x08016ea8, 0x080171a8, 0x08017270, 0x0801732c, 0x08017498, 0x080175c8]
for a in sorted(elements):
    fn = fm.getFunctionContaining(af.getAddress(a))
    if fn is None:
        continue
    prev = fm.getFunctionBefore(af.getAddress(a))
    nxt = fm.getFunctionAfter(af.getAddress(a))
    print(hex(a), 'in', fn.getName(), 'prev', str(prev.getEntryPoint()) if prev else None,
          'next', str(nxt.getEntryPoint()) if nxt else None)

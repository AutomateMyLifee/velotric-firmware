# PyGhidra: climb the call tree from the element updaters to the screen
# dispatcher; dump glyph/unit APIs and every caller of the glyph primitive.
from java.io import File
import re

OUT = '/home/hermes/projects/velotric-firmware/ghidra_out'
File(OUT).mkdirs()
fm = currentProgram.getFunctionManager()
af = currentProgram.getAddressFactory().getDefaultAddressSpace()
refmgr = currentProgram.getReferenceManager()

from ghidra.app.decompiler import DecompInterface
di = DecompInterface()
di.openProgram(currentProgram)

done = set()

def dec(fn, timeout=300):
    if str(fn.getEntryPoint()) in done:
        return None
    done.add(str(fn.getEntryPoint()))
    d = di.decompileFunction(fn, timeout, monitor)
    if d.decompileCompleted():
        return d.getDecompiledFunction().getC()
    print('DECOMP FAIL', fn.getEntryPoint(), d.getErrorMessage())
    return None

def callers_of(addr):
    out = {}
    for ref in refmgr.getReferencesTo(af.getAddress(addr)):
        f = fm.getFunctionContaining(ref.getFromAddress())
        if f is not None:
            out[str(f.getEntryPoint())] = f
    return out

def dump_callers(addr, tag, depth=1):
    level = callers_of(addr)
    wrote = 0
    for ep, f in sorted(level.items()):
        c = dec(f)
        if c:
            with open(OUT + '/%s_%s.c' % (tag, ep), 'w') as fh:
                fh.write('// %s @ %s\n' % (f.getName(), ep))
                fh.write(c)
            wrote += 1
        if depth > 1:
            sub = callers_of(int(ep, 16))
            for sep, sf in sorted(sub.items()):
                sc = dec(sf)
                if sc:
                    with open(OUT + '/%s-up_%s.c' % (tag, sep), 'w') as fh:
                        fh.write('// %s @ %s\n' % (sf.getName(), sep))
                        fh.write(sc)
                    wrote += 1
    print('%s: dumped %d callers' % (tag, wrote))

# unit-glyph primitive and glyph prims
for name, a in (('unit_0801f290', 0x0801f290), ('glyph_adv_0801f5a0', 0x0801f5a0),
                ('glyph_draw_0801f604', 0x0801f604), ('width_080105f8', 0x080105f8)):
    fn = fm.getFunctionAt(af.getAddress(a))
    if fn is not None:
        c = dec(fn)
        if c:
            with open(OUT + '/' + name + '.c', 'w') as f:
                f.write('// %s @ %s\n' % (fn.getName(), fn.getEntryPoint()))
                f.write(c)

# callers of the 12 element updaters (one level up = screen dispatch)
elements = [0x08016aa0, 0x08016bd4, 0x08016c88, 0x08016d24, 0x08016de0,
            0x08016ea8, 0x080171a8, 0x08017270, 0x0801732c, 0x08017498,
            0x080175c8, 0x080163cc]
ups = {}
for a in elements:
    for ep, f in callers_of(a).items():
        ups[ep] = f
for ep, f in sorted(ups.items()):
    c = dec(f)
    if c:
        with open(OUT + '/dispatch_%s.c' % ep, 'w') as fh:
            fh.write('// %s @ %s\n' % (f.getName(), ep))
            fh.write(c)
print('dispatch candidates:', len(ups))

# all FUN_0801f290 unit-glyph call sites with constant args (unit id table)
units = []
for ref in refmgr.getReferencesTo(af.getAddress(0x0801f290)):
    f = fm.getFunctionContaining(ref.getFromAddress())
    units.append((str(ref.getFromAddress()), f.getEntryPoint() if f else None))
print('unit-glyph call sites:', len(units))

# every caller of the raw glyph primitive (all text elements on all screens)
g = callers_of(0x0801f5a0)
print('glyph-prim callers:', len(g))
with open(OUT + '/glyph_callers.txt', 'w') as fh:
    for ep, f in sorted(g.items()):
        fh.write('%s %s\n' % (ep, f.getName()))

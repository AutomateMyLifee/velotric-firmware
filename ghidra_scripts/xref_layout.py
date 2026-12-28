# PyGhidra: decompile the text-draw primitive + every caller; build a screen-layout
# table of all constant-argument draw calls (element positions/styles).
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

def dec(fn, timeout=200):
    d = di.decompileFunction(fn, timeout, monitor)
    if d.decompileCompleted():
        return d.getDecompiledFunction().getC()
    print('DECOMP FAIL', fn.getName(), d.getErrorMessage())
    return None

DRAW = 0x0801f3a4
CLEAR = 0x0801f248
sprintf_addr = 0x080296d4
strlen_addr = 0x0800023a

for name, a in (('draw_0801f3a4', DRAW), ('clear_0801f248', CLEAR),
               ('sprintf_080296d4', sprintf_addr), ('strlen_0800023a', strlen_addr),
               ('width_080105f8', 0x080105f8)):
    fn = fm.getFunctionAt(af.getAddress(a))
    if fn is not None:
        c = dec(fn)
        if c:
            with open(OUT + '/' + name + '.c', 'w') as f:
                f.write('// %s @ %s\n' % (fn.getName(), fn.getEntryPoint()))
                f.write(c)
    else:
        print('no function at', hex(a))

# every caller of DRAW: decompile + regex constant-arg calls
callers = {}
for ref in refmgr.getReferencesTo(af.getAddress(DRAW)):
    f = fm.getFunctionContaining(ref.getFromAddress())
    if f is not None:
        callers[f.getEntryPoint()] = f

layout = []
with open(OUT + '/layout_calls.txt', 'w') as rep:
    for ep, f in sorted(callers.items()):
        c = dec(f, 300)
        if c is None:
            continue
        with open(OUT + '/caller_%s.c' % ep, 'w') as cf:
            cf.write('// %s @ %s\n' % (f.getName(), ep))
            cf.write(c)
        for m in re.finditer(r'FUN_0801f3a4\(([^;]{0,120}?)\);', c):
            args = [a.strip() for a in m.group(1).split(',')]
            rep.write('%s (%s): %s\n' % (ep, f.getName(), ', '.join(args)))
            layout.append((str(ep), args))

print('callers of draw:', len(callers))
print('draw call sites total:', len(layout))

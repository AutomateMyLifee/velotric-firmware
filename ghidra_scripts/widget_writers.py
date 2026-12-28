# PyGhidra: find all references to DAT_0801ee3c / DAT_0801ee38 (widget table),
# and decompile the containing functions.
OUT = '/home/hermes/projects/velotric-firmware/ghidra_out'
fm = currentProgram.getFunctionManager()
af = currentProgram.getAddressFactory().getDefaultAddressSpace()
refmgr = currentProgram.getReferenceManager()
from ghidra.app.decompiler import DecompInterface
di = DecompInterface(); di.openProgram(currentProgram)

funcs = set()
for a in (0x0801ee3c, 0x0801ee38, 0x0801ee40):
    addr = af.getAddress(a)
    for r in refmgr.getReferencesTo(addr):
        f = fm.getFunctionContaining(r.getFromAddress())
        if f: funcs.add((f.getEntryPoint().getOffset(), f.getName()))
        print('ref to %#x from %s' % (a, r.getFromAddress()))
print('functions touching widget table ptrs:', len(funcs))
for ep, name in sorted(funcs):
    f = fm.getFunctionAt(af.getAddress(ep))
    d = di.decompileFunction(f, 400, monitor)
    if d.decompileCompleted():
        c = d.getDecompiledFunction().getC()
        open('%s/widget_%s.c' % (OUT, hex(ep)[2:]), 'w').write(c)
        print('dumped widget_%s (%d chars)' % (hex(ep)[2:], len(c)))

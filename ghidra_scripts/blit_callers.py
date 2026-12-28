# PyGhidra: callers of the direct blit FUN_0801f4d4 (bypasses icon-id API).
OUT = '/home/hermes/projects/velotric-firmware/ghidra_out'
fm = currentProgram.getFunctionManager()
af = currentProgram.getAddressFactory().getDefaultAddressSpace()
refmgr = currentProgram.getReferenceManager()
from ghidra.app.decompiler import DecompInterface
di = DecompInterface(); di.openProgram(currentProgram)
import re

funcs = set()
for r in refmgr.getReferencesTo(af.getAddress(0x0801f4d4)):
    f = fm.getFunctionContaining(r.getFromAddress())
    if f: funcs.add(f.getEntryPoint().getOffset())
    print('ref from', r.getFromAddress())
print('direct-blit caller functions:', [hex(x) for x in sorted(funcs)])
for ep in sorted(funcs):
    f = fm.getFunctionAt(af.getAddress(ep))
    d = di.decompileFunction(f, 600, monitor)
    if d.decompileCompleted():
        c = d.getDecompiledFunction().getC()
        open('%s/blitfn_%s.c' % (OUT, hex(ep)[2:]), 'w').write(c)
        print('%s: %d chars' % (hex(ep), len(c)))

# PyGhidra: decompile FUN_08017adc (page label painter) and its callers.
OUT = '/home/hermes/projects/velotric-firmware/ghidra_out'
fm = currentProgram.getFunctionManager()
af = currentProgram.getAddressFactory().getDefaultAddressSpace()
refmgr = currentProgram.getReferenceManager()
from ghidra.app.decompiler import DecompInterface
di = DecompInterface(); di.openProgram(currentProgram)
import re

def dec(addr, label, recursive=False):
    f = fm.getFunctionAt(af.getAddress(addr))
    if f is None:
        print('no fn at', hex(addr)); return None
    d = di.decompileFunction(f, 600, monitor)
    if not d.decompileCompleted():
        print('fail', hex(addr)); return None
    c = d.getDecompiledFunction().getC()
    open('%s/%s.c' % (OUT, label), 'w').write(c)
    calls = {}
    for m in re.findall(r'FUN_([0-9a-f]{8})\(', c):
        calls[m] = calls.get(m, 0) + 1
    print('%s: %d chars, callees=%s' % (label, len(c), calls))
    return c

dec(0x08017adc, 'pagelabel_08017adc')
for a in (0x08017adc,):
    for r in refmgr.getReferencesTo(af.getAddress(a)):
        f = fm.getFunctionContaining(r.getFromAddress())
        print('caller of %#x: %s in %s' % (a, r.getFromAddress(), f.getEntryPoint() if f else '?'))

# PyGhidra: decompile the page-system callers 080179c4, 08017b28 and their callers.
OUT = '/home/hermes/projects/velotric-firmware/ghidra_out'
fm = currentProgram.getFunctionManager()
af = currentProgram.getAddressFactory().getDefaultAddressSpace()
refmgr = currentProgram.getReferenceManager()
from ghidra.app.decompiler import DecompInterface
di = DecompInterface(); di.openProgram(currentProgram)
import re

def dec(addr, label):
    f = fm.getFunctionAt(af.getAddress(addr))
    if f is None:
        print('no fn at', hex(addr)); return
    d = di.decompileFunction(f, 900, monitor)
    if not d.decompileCompleted():
        print('fail', hex(addr)); return
    c = d.getDecompiledFunction().getC()
    open('%s/%s.c' % (OUT, label), 'w').write(c)
    calls = {}
    for m in re.findall(r'FUN_([0-9a-f]{8})\(', c):
        calls[m] = calls.get(m, 0) + 1
    ids = sorted(set(int(x, 0) for x in re.findall(r'FUN_0801f290\([^;)]*?,(0x[0-9a-f]+|\d+),', c)))
    print('%s (%s): %d chars, icons=%s' % (label, hex(addr), len(c), [hex(i) for i in ids][:30]))
    print('  callees:', calls)

for a, l in ((0x080179c4, 'pagec_080179c4'), (0x08017b28, 'pagec_08017b28')):
    dec(a, l)
    for r in refmgr.getReferencesTo(af.getAddress(a)):
        f = fm.getFunctionContaining(r.getFromAddress())
        print('caller of %#x: %s in %s' % (a, r.getFromAddress(), f.getEntryPoint() if f else '?'))

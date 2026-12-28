# PyGhidra: decompile FUN_0801ee40 (slot renderer), FUN_0801edf8, FUN_08001f78,
# and find callers of the walker 0x801eb20 / renderer.
OUT = '/home/hermes/projects/velotric-firmware/ghidra_out'
fm = currentProgram.getFunctionManager()
af = currentProgram.getAddressFactory().getDefaultAddressSpace()
refmgr = currentProgram.getReferenceManager()
from ghidra.app.decompiler import DecompInterface
di = DecompInterface(); di.openProgram(currentProgram)
import re

for name, addr in (('slotrender_0801ee40', 0x0801ee40), ('slotrefresh_0801edf8', 0x0801edf8),
                   ('speedfn_08001f78', 0x08001f78)):
    f = fm.getFunctionAt(af.getAddress(addr))
    if f is None:
        print('no fn at', hex(addr)); continue
    d = di.decompileFunction(f, 900, monitor)
    if d.decompileCompleted():
        c = d.getDecompiledFunction().getC()
        open('%s/%s.c' % (OUT, name), 'w').write(c)
        ids = sorted(set(int(x, 0) for x in re.findall(r'FUN_0801f290\([^;)]*?,(0x[0-9a-f]+|\d+),', c)))
        calls = {}
        for m in re.findall(r'FUN_([0-9a-f]{8})\(', c):
            calls[m] = calls.get(m, 0) + 1
        print('%s: %d chars, icons=%s' % (name, len(c), [hex(i) for i in ids][:40]))
        print('  callees:', calls)

# callers of walker + renderer
for a in (0x0801eb20, 0x0801ee40):
    refs = [r.getFromAddress() for r in refmgr.getReferencesTo(af.getAddress(a))]
    print('callers of %#x: %s' % (a, [str(x) for x in refs]))

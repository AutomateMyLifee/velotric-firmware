# PyGhidra: all callers of glyph draw FUN_0801f604 and string draw FUN_0801f3a4.
OUT = '/home/hermes/projects/velotric-firmware/ghidra_out'
fm = currentProgram.getFunctionManager()
af = currentProgram.getAddressFactory().getDefaultAddressSpace()
refmgr = currentProgram.getReferenceManager()
from ghidra.app.decompiler import DecompInterface
di = DecompInterface(); di.openProgram(currentProgram)
import re

def callers_of(addr):
    return sorted(set(fm.getFunctionContaining(r.getFromAddress()).getEntryPoint().getOffset()
                      for r in refmgr.getReferencesTo(af.getAddress(addr))
                      if fm.getFunctionContaining(r.getFromAddress()) is not None))

gs = callers_of(0x0801f604)
sd = callers_of(0x0801f3a4)
print('glyph-draw callers:', [hex(x) for x in gs])
print('string-draw callers:', [hex(x) for x in sd])
for ep in sorted(set(gs + sd)):
    f = fm.getFunctionAt(af.getAddress(ep))
    d = di.decompileFunction(f, 600, monitor)
    if d.decompileCompleted():
        c = d.getDecompiledFunction().getC()
        open('%s/textfn_%s.c' % (OUT, hex(ep)[2:]), 'w').write(c)
        # find draw coords + fmt strings
        fmts = re.findall(r's_([0-9a-f]{8})', c)
        coords = re.findall(r'FUN_0801f3a4\(([^)]*)\)', c)
        print('%s: %d chars, %d stringdraws, first calls: %s' % (hex(ep), len(c), len(coords), coords[:3]))

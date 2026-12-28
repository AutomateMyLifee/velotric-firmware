# PyGhidra: decompile functions containing 0x80086b4, 0x8002f94, 0x801fba8
OUT = '/home/hermes/projects/velotric-firmware/ghidra_out'
fm = currentProgram.getFunctionManager()
af = currentProgram.getAddressFactory().getDefaultAddressSpace()
from ghidra.app.decompiler import DecompInterface
di = DecompInterface(); di.openProgram(currentProgram)

for a in (0x080086b4, 0x08002f94, 0x0801fba8):
    f = fm.getFunctionContaining(af.getAddress(a))
    if f is None:
        print('no fn at', hex(a)); continue
    d = di.decompileFunction(f, 600, monitor)
    if d.decompileCompleted():
        c = d.getDecompiledFunction().getC()
        open('%s/gapuser_%s.c' % (OUT, hex(f.getEntryPoint().getOffset())[2:]), 'w').write(c)
        print('%s contains %#x: %d chars' % (f.getEntryPoint(), a, len(c)))
    else:
        print('fail', hex(a))

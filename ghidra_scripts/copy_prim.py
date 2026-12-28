# PyGhidra: decompile the low-level pixel copy + clip + font width table users.
from java.io import File

OUT = '/home/hermes/projects/velotric-firmware/ghidra_out'
fm = currentProgram.getFunctionManager()
af = currentProgram.getAddressFactory().getDefaultAddressSpace()

from ghidra.app.decompiler import DecompInterface
di = DecompInterface()
di.openProgram(currentProgram)

for name, a in (('pixcopy_08024c48', 0x08024c48), ('setup_0801fd68', 0x0801fd68),
                ('blit_0801f4d4', 0x0801f4d4)):
    fn = fm.getFunctionAt(af.getAddress(a))
    if fn is None:
        print('no fn at', hex(a))
        continue
    d = di.decompileFunction(fn, 300, monitor)
    if d.decompileCompleted():
        open(OUT + '/' + name + '.c', 'w').write(d.getDecompiledFunction().getC())
        print('dumped', name)
    else:
        print('fail', name, d.getErrorMessage())

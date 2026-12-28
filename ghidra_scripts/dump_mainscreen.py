# PyGhidra: decompile the function containing 0x801ace6 (caller of bottom-strip
# painter) plus its immediate neighborhood, and dump icon/string draw calls.
from java.io import File

OUT = '/home/hermes/projects/velotric-firmware/ghidra_out'
fm = currentProgram.getFunctionManager()
af = currentProgram.getAddressFactory().getDefaultAddressSpace()

from ghidra.app.decompiler import DecompInterface
di = DecompInterface()
di.openProgram(currentProgram)

target = af.getAddress(0x0801ace6)
f = fm.getFunctionContaining(target)
if f is None:
    print('no function contains 0801ace6')
else:
    print('containing func:', f.getName(), f.getEntryPoint())
    d = di.decompileFunction(f, 600, monitor)
    if d.decompileCompleted():
        c = d.getDecompiledFunction().getC()
        open(OUT + '/mainscreen_' + hex(f.getEntryPoint().getOffset())[2:] + '.c', 'w').write(c)
        print('dumped', len(c), 'chars')
        # quick summary: icon ids used
        import re
        ids = sorted(set(int(m, 16) for m in re.findall(r'FUN_0801f290\([^;]*?,(0x[0-9a-f]+|\d+),', c)))
        print('icon ids:', [hex(i) for i in ids][:40])
        calls = {}
        for m in re.findall(r'FUN_([0-9a-f]{8})\(', c):
            calls[m] = calls.get(m, 0) + 1
        print('callees:', calls)
    else:
        print('decompile failed:', d.getErrorMessage())

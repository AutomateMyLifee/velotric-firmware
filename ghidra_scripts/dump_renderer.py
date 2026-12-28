# PyGhidra: decompile FUN_0801ee08 and everything it calls (2 levels).
OUT = '/home/hermes/projects/velotric-firmware/ghidra_out'
fm = currentProgram.getFunctionManager()
af = currentProgram.getAddressFactory().getDefaultAddressSpace()
from ghidra.app.decompiler import DecompInterface
di = DecompInterface(); di.openProgram(currentProgram)

import re
done = set()
def dump(addr, label, depth=0):
    if addr in done or depth > 2: return
    done.add(addr)
    f = fm.getFunctionAt(af.getAddress(addr))
    if f is None:
        print('no fn at', hex(addr)); return
    d = di.decompileFunction(f, 600, monitor)
    if not d.decompileCompleted():
        print('fail', hex(addr)); return
    c = d.getDecompiledFunction().getC()
    open('%s/render_%s.c' % (OUT, label), 'w').write(c)
    calls = {}
    for m in re.findall(r'FUN_([0-9a-f]{8})\(', c):
        calls[m] = calls.get(m, 0) + 1
    ids = sorted(set(int(x, 0) for x in re.findall(r'FUN_0801f290\([^;)]*?,(0x[0-9a-f]+|\d+),', c)))
    print('%s%s: %d chars, icons=%s' % ('  '*depth, hex(addr), len(c), [hex(i) for i in ids][:30]))
    if len(c) < 6000:
        print('%s  callees: %s' % ('  '*depth, calls))
    for t, n in sorted(calls.items(), key=lambda kv: -kv[1])[:12]:
        if n >= 2 or depth == 0:
            dump(int(t, 16), t, depth+1)

dump(0x0801ee08, '0801ee08')

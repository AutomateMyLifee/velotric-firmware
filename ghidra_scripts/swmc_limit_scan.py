# Ghidra postScript: hunt speed-limit constants in SWMC V013
import struct

TARGETS = {322:'0.1km/h 20mph', 451:'0.1km/h 28mph', 321:'0.1km/h 20mph-', 450:'0.1km/h 28mph-',
           320:'0.1km/h', 402:'0.1km/h 25mph', 894:'cm/s 20mph', 1253:'cm/s 28mph',
           32:'km/h 20mph', 45:'km/h 28mph', 28:'mph 28', 20:'mph 20', 24:'km/h 15'}
af = currentProgram.getAddressFactory().getDefaultAddressSpace()
fm = currentProgram.getFunctionManager()
listing = currentProgram.getListing()
di = listing.getDefinedInstructions(True)

hits = []   # (addr, kind, value, func)
for ins in di:
    m = ins.getMnemonicString()
    ops = ins.getOpObjects(ins.getNumOperands()-1) if ins.getNumOperands() > 0 else []
    # immediates in any operand
    from ghidra.program.model.scalar import Scalar
    for o in ins.getOpObjects():
        if isinstance(o, Scalar):
            v = o.getUnsignedValue()
            if (v & 0xFFFFFFFF) != v:
                v = o.getUnsignedValue() & 0xFFFF
            if v in TARGETS:
                f = fm.getFunctionContaining(ins.getAddress())
                hits.append((ins.getAddress().getOffset(), m + ' ' + str(ins), v, str(f) if f else '?'))

# literal pool refs: defined data referenced by code, values in targets
mem = currentProgram.getMemory()
from ghidra.program.model.data import UnknownDataType
it = listing.getDefinedData(True)
for d in it:
    try:
        v = d.getValue()
    except:
        continue
    try:
        iv = v.getUnsignedValue() if hasattr(v, 'getUnsignedValue') else None
    except:
        iv = None
    if iv is not None and iv in TARGETS:
        refs = [str(r.getFromAddress()) for r in d.getReferenceIteratorTo()]
        hits.append((d.getAddress().getOffset(), 'DATA ' + str(d) + ' refs=' + ','.join(refs[:3]), iv, ''))

print('TOTAL HITS:', len(hits))
for a, txt, v, fn in hits:
    print('%#x [%s] val=%d(%s) :: %s' % (a, fn, v, TARGETS[v], txt))

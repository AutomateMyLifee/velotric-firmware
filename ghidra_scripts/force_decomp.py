# PyGhidra: decompile code around 0x801eb00-0x801ec00 even if undefined.
OUT = '/home/hermes/projects/velotric-firmware/ghidra_out'
fm = currentProgram.getFunctionManager()
af = currentProgram.getAddressFactory().getDefaultAddressSpace()
from ghidra.app.decompiler import DecompInterface
di = DecompInterface(); di.openProgram(currentProgram)
from ghidra.program.model.symbol import SourceType

targets = [0x0801eb50, 0x0801eb00, 0x0801eb20]
f = None
for t in targets:
    f = fm.getFunctionContaining(af.getAddress(t))
    if f: break
if f is None:
    # walk back to find function start via disassembly: try creating at 0x801eb00-ish
    # find a plausible start: scan back for PUSH {rX, LR}
    a = af.getAddress(0x0801eb00)
    # just create function at candidate starts until one contains 0x801eb50
    for start in (0x0801eae0, 0x0801eaf0, 0x0801eb00, 0x0801eb10, 0x0801eb20, 0x0801eb30, 0x0801eb40):
        sa = af.getAddress(start)
        try:
            cf = fm.getFunctionAt(sa)
            if cf is None:
                cf = createFunction(sa, 'forced_' + hex(start)[2:])
            if cf is not None:
                body = cf.getBody()
                if 0x0801eb50 >= body.getMinAddress().getOffset() and 0x0801eb50 <= body.getMaxAddress().getOffset():
                    f = cf
                    break
        except Exception as e:
            pass
if f:
    print('function:', f.getName(), f.getEntryPoint())
    d = di.decompileFunction(f, 900, monitor)
    if d.decompileCompleted():
        c = d.getDecompiledFunction().getC()
        open(OUT + '/widget_walker.c', 'w').write(c)
        print('dumped %d chars' % len(c))
    else:
        print('fail:', d.getErrorMessage())
else:
    print('no function found; disassembling instead')
    # dump raw disasm of the region
    listing = currentProgram.getListing()
    ins = listing.getInstructions(af.getAddress(0x0801eb00), True)
    out = []
    for i in range(300):
        try:
            x = ins.next()
        except StopIteration:
            break
        out.append('%s  %s %s' % (x.getAddress(), x.getMnemonicString(), x.toString()))
    open(OUT + '/widget_walker_disasm.txt', 'w').write('\n'.join(out))
    print('disasm dumped')

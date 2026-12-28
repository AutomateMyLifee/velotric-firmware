# PyGhidra post-script: dump functions + cross-references of interesting
# strings/constants, decompile every function that touches them.
from java.io import File

OUT = '/home/hermes/projects/velotric-firmware/ghidra_out'
File(OUT).mkdirs()

fm = currentProgram.getFunctionManager()
refmgr = currentProgram.getReferenceManager()
af = currentProgram.getAddressFactory().getDefaultAddressSpace()

from ghidra.app.decompiler import DecompInterface
di = DecompInterface()
di.openProgram(currentProgram)

with open(OUT + '/functions.txt', 'w') as f:
    for fn in fm.getFunctions(True):
        f.write('%s %s %d\n' % (fn.getEntryPoint(), fn.getName(),
                               fn.getBody().getNumAddresses()))

# targets: file offsets determined by strings scan (mapping A)
targets = {
    0x08017430: 'fmt_%02d_%02d',
    0x0801743C: 'fmt_%03d_%02d',
    0x08017590: 'fmt_hms',
    0x08016B48: 'fmt_d_dot_d',
    0x08017250: 'fmt_d_dot_d2',
    0x08310D0: 'ascii_charset_font',
    0x08017193: 'fmt_zone',
    0x0801FE84: 'APP_VERSION',
    0x08028A57: 'SWFM_fmt',
}

done = set()
with open(OUT + '/recon.txt', 'w') as report:
    for a, name in sorted(targets.items()):
        addr = af.getAddress(a)
        refs = list(refmgr.getReferencesTo(addr))
        report.write('=== %s @ %s : %d refs\n' % (name, hex(a), len(refs)))
        for r in refs:
            fa = r.getFromAddress()
            func = fm.getFunctionContaining(fa)
            report.write('  from %s in %s\n' % (fa, func))
            if func is not None and func.getEntryPoint() not in done:
                done.add(func.getEntryPoint())
                d = di.decompileFunction(func, 180, monitor)
                if d.decompileCompleted():
                    fn_c = d.getDecompiledFunction().getC()
                    fn_file = OUT + '/' + name + '__' + str(func.getEntryPoint()) + '.c'
                    with open(fn_file, 'w') as cf:
                        cf.write('// %s @ %s\n' % (func.getName(), func.getEntryPoint()))
                        cf.write(fn_c)
                else:
                    report.write('    (decompile failed: %s)\n' % d.getErrorMessage())
print('dump_recon: wrote', OUT)

# PyGhidra: for each of the 91 icon-caller functions, count references TO its
# entrypoint (live vs dead code separation).
from java.io import File

OUT = '/home/hermes/projects/velotric-firmware/ghidra_out'
fm = currentProgram.getFunctionManager()
af = currentProgram.getAddressFactory().getDefaultAddressSpace()
refmgr = currentProgram.getReferenceManager()

lines = [l.split()[0] for l in open(OUT + '/icon_summary.txt')]
res = []
for ep in lines:
    a = af.getAddress(int(ep, 16))
    f = fm.getFunctionAt(a)
    if f is None:
        res.append((ep, -1))
        continue
    refs = [r for r in refmgr.getReferencesTo(a)]
    res.append((ep, len(refs)))
live = [(e, n) for e, n in res if n > 0]
dead = [(e, n) for e, n in res if n == 0]
print('LIVE (referenced):', len(live))
for e, n in sorted(live):
    print('  %s: %d refs' % (e, n))
print('DEAD (no refs):', len(dead))
print('  ' + ' '.join(e for e, _ in dead))
open(OUT + '/liveness.txt', 'w').write(
    'LIVE\n' + '\n'.join('%s %d' % t for t in live) + '\nDEAD\n' + '\n'.join(e for e, _ in dead))

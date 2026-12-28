# PyGhidra post-script: remap raw import to flash base 0x08000000, then run analysis.
# The raw-binary importer maps the file at 0x0; this script removes that block,
# recreates it at 0x08000000 (mapping A: file offset == flash offset, validated by
# pointer/string cross-checks), then runs the full auto-analysis synchronously.
# Runs after import; headless saves the program when the run completes.

BIN = '/home/hermes/projects/velotric-firmware/bin/tempo_r01/SWDP-DT-R01-1-V040.bin'
BASE = 0x08000000

mem = currentProgram.getMemory()
for b in list(mem.getBlocks()):
    mem.removeBlock(b, monitor)

with open(BIN, 'rb') as f:
    data = f.read()

from java.io import ByteArrayInputStream
af = currentProgram.getAddressFactory().getDefaultAddressSpace()
start = af.getAddress(BASE)
ais = ByteArrayInputStream(bytes(data))
blk = mem.createInitializedBlock('flash', start, ais, len(data), monitor, False)
print('fixbase: block recreated at', hex(BASE), 'size', len(data))

from ghidra.app.plugin.core.analysis import AutoAnalysisManager
mgr = AutoAnalysisManager.getInstance(currentProgram)
try:
    mgr.initializeOptions(None)
except Exception:
    pass
try:
    ok = mgr.startAnalysis(monitor, True)
except TypeError:
    ok = mgr.startAnalysis(monitor)
except Exception as e:
    print('fixbase: startAnalysis error:', e)
    ok = False
print('fixbase: analysis finished, ok =', ok)

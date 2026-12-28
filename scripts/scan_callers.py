"""Proper whole-image Thumb scan with resync on invalid data:
collect MOVW/MOVT-materialized constants and BL/B targets; find who calls the
icon-drawing UI functions."""
import struct
import capstone

d = open('/home/hermes/projects/velotric-firmware/bin/tempo_r01/SWDP-DT-R01-1-V040.bin', 'rb').read()
BASE = 0x08000000

targets = set()
# every icon caller function from the summary
for l in open('/home/hermes/projects/velotric-firmware/ghidra_out/icon_summary.txt'):
    targets.add(int(l.split()[0], 16))
print('targets:', len(targets))

md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB)
md.skipdata = False

def scan_region(start, end):
    """Linear disasm with resync; yield instructions."""
    pos = start
    while pos < end:
        ok = False
        for ins in md.disasm(d[pos:end], BASE + pos):
            ok = True
            yield ins
            pos = ins.address - BASE + ins.size
            # detect movw+movt pairs
        if not ok:
            pos += 2

found = {}
last_movw = {}
for ins in scan_region(0x3C, len(d)):
    m = ins.mnemonic
    if m in ('movw',):
        parts = ins.op_str.split(', ')
        if len(parts) == 2 and parts[1].startswith('#'):
            try:
                last_movw[parts[0]] = (int(parts[1][1:], 0), ins.address)
            except ValueError:
                pass
    elif m == 'movt':
        parts = ins.op_str.split(', ')
        if len(parts) == 2 and parts[0] in last_movw and parts[1].startswith('#'):
            lo, a0 = last_movw.pop(parts[0])
            try:
                hi = int(parts[1][1:], 0)
            except ValueError:
                continue
            val = ((hi << 16) | lo) & 0xFFFFFFFF
            if val in targets or (val & ~1) in targets:
                found.setdefault(val & ~1, []).append(ins.address)
    elif m in ('bl',):
        # BL target
        parts = ins.op_str.split('#')
        if len(parts) == 2:
            try:
                t = int(parts[1], 0)
            except ValueError:
                continue
            if t in targets:
                found.setdefault(t, []).append(ins.address)

print('callers found:')
for t in sorted(found):
    print('  %#x <- %s' % (t, [hex(x) for x in found[t]][:6]))

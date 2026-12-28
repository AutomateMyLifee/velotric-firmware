"""Disassemble FUN_0801f290 (icon draw) + its literal pool; also dump the pool words."""
import struct
import capstone

d = open('/home/hermes/projects/velotric-firmware/bin/tempo_r01/SWDP-DT-R01-1-V040.bin', 'rb').read()
md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB)
md.detail = True

start, length = 0x1f290, 0x118
for ins in md.disasm(d[start:start+length], 0x0801f290):
    extra = ''
    if ins.mnemonic == 'ldr' and '[pc' in ins.op_str:
        # resolve literal pool
        import re
        m = re.search(r'#(0x[0-9a-f]+|\d+)', ins.op_str)
        if m:
            imm = int(m.group(1), 0)
            pc = (ins.address + 4) & ~3
            fo = pc + imm - 0x08000000
            if 0 <= fo <= len(d) - 4:
                extra = '  ; pool@%#x = %08x' % (pc + imm, struct.unpack_from('<I', d, fo)[0])
    print('%08x  %-8s %-40s%s' % (ins.address, ins.mnemonic, ins.op_str, extra))
print('--- raw pool bytes 0x1f38c..0x1f3b8')
for i in range(0x1f38c, 0x1f3b8, 16):
    print('%06x  %s' % (i, ' '.join('%02x' % b for b in d[i:i+16])))

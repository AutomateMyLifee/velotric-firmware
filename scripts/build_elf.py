"""Wrap the raw SWDP flash image in a minimal ELF32 ARM executable so Ghidra's
ELF loader maps it at the real flash base (PT_LOAD vaddr = 0x08000000),
removing the need for any memory-block post-surgery."""
import struct, sys

src, dst = sys.argv[1], sys.argv[2]
BASE = 0x08000000

img = open(src, 'rb').read()
PHOFF = 52
PHNUM = 1
IMGOFF = 0x1000

# ELF32 header: LE, EM_ARM, ET_EXEC, EABI5
# ELF32 little-endian header, field by field (52 bytes total)
ehdr = struct.pack('<4s5B7B',
    b'\x7fELF', 1, 1, 1, 0, 0,   # EI_MAG, CLASS32, DATA2LSB, VERSION, OSABI, ABIVERSION
    0, 0, 0, 0, 0, 0, 0)        # 7 pad bytes
ehdr += struct.pack('<HHIIIIIHHHHHH',
    2,      # e_type ET_EXEC
    40,     # e_machine EM_ARM
    1,      # e_version
    BASE,   # e_entry
    PHOFF,  # e_phoff
    0,      # e_shoff
    0,      # e_flags
    52,     # e_ehsize
    32,     # e_phentsize
    PHNUM,  # e_phnum
    40,     # e_shentsize
    0,      # e_shnum
    0)      # e_shstrndx
# program header: one PT_LOAD covering the image at flash base
phdr = struct.pack('<8I',
    1,          # p_type PT_LOAD
    0,          # p_offset
    BASE,       # p_vaddr
    BASE,       # p_paddr
    PHOFF + 32 * PHNUM,  # p_filesz: headers + image (see note below)
    PHOFF + 32 * PHNUM,  # p_memsz
    7,          # p_flags RWX
    0x1000)     # p_align

# Put image at file offset 0x1000, and patch p_offset/p_filesz accordingly
gap = IMGOFF - (PHOFF + 32 * PHNUM)
phdr = struct.pack('<8I', 1, IMGOFF, BASE, BASE, len(img), len(img), 7, 0x1000)

out = bytearray(ehdr) + bytearray(phdr) + bytearray(gap) + bytearray(img)
open(dst, 'wb').write(out)
print('wrote', dst, len(out), 'bytes; PT_LOAD at', hex(BASE))

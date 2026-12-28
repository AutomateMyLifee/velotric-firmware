# pyghidra: import swmc_v13.img raw at 0x08000000 with the display's language, analyze
import pyghidra

# discover the language id the working SWDP ELF project used
with pyghidra.open_program('/home/hermes/projects/velotric-firmware/ghidra_proj2/SWDP-V040.elf',
                           project_location='/home/hermes/projects/velotric-firmware/ghidra_proj2',
                           project_name='velotric', analyze=False) as flat:
    print('SWDP language id:', flat.getCurrentProgram().getLanguageID())

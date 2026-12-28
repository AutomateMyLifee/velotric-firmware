# Ghidra postScript: print this program's language + compiler spec ids
print('LANGUAGE_ID=' + str(currentProgram.getLanguageID()))
print('CSPEC_ID=' + str(currentProgram.getCompilerSpec().getCompilerSpecID()))

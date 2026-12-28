// FUN_08015e0c @ 08015e0c

void FUN_08015e0c(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  if ((param_1 < 499) && (0x1da < param_1)) {
    if (*DAT_08015e54 == '\0') {
      *DAT_08015e54 = '\x01';
      param_4 = 0;
      FUN_0801f248(0,0,0x140,0xaa,0);
    }
    FUN_0801f290(0x3c,0x36,param_1 & 0xffff,0,param_4);
  }
  else {
    *DAT_08015e54 = '\0';
  }
  return;
}


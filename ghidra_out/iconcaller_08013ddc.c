// FUN_08013ddc @ 08013ddc

void FUN_08013ddc(uint param_1)

{
  uint uVar1;
  
  uVar1 = (param_1 << 0x10) >> 0x18;
  if (((param_1 & 0xff) == 2) || ((param_1 & 0xff) == 3)) {
    if (uVar1 == 3) {
      FUN_0801f290(0x37,0x3b,0xe8,0);
      if (*(char *)(DAT_08013f78 + 0xc6d) == *(char *)(DAT_08013f78 + 0xc6f)) {
        FUN_0801f290(0x37,0x3b,0x243,0);
        FUN_0801f290(0x100,0x3b,0x247,0);
      }
      else if (*(char *)(DAT_08013f78 + 0xc6e) == *(char *)(DAT_08013f78 + 0xc6f)) {
        FUN_0801f290(0x37,0x65,0x241,0);
        FUN_0801f290(0x100,0x65,0x245,0);
      }
    }
    else if (uVar1 == 2) {
      FUN_0801f290(0x44,0x3b,0x52,0);
      if (*(char *)(DAT_08013f78 + 0xc6d) == *(char *)(DAT_08013f78 + 0xc6f)) {
        FUN_0801f290(0x44,0x3b,0x243,0);
        FUN_0801f290(0xf3,0x3b,0x247,0);
      }
      else if (*(char *)(DAT_08013f78 + 0xc6e) == *(char *)(DAT_08013f78 + 0xc6f)) {
        FUN_0801f290(0x44,0x65,0x241,0);
        FUN_0801f290(0xf3,0x65,0x245,0);
      }
    }
    else if (uVar1 == 1) {
      FUN_0801f290(0x44,0x3b,0xfc,0);
      if (*(char *)(DAT_08013f78 + 0xc6d) == *(char *)(DAT_08013f78 + 0xc6f)) {
        FUN_0801f290(0x44,0x3b,0xff,0);
        FUN_0801f290(0xda,0x3b,0x103,0);
      }
      else if (*(char *)(DAT_08013f78 + 0xc6e) == *(char *)(DAT_08013f78 + 0xc6f)) {
        FUN_0801f290(0x44,0x65,0xfd,0);
        FUN_0801f290(0xda,0x65,0x101,0);
      }
    }
  }
  return;
}


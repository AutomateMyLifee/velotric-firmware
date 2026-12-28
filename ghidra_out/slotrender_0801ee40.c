
undefined4 FUN_0801ee40(int param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = DAT_0801eef4;
  if (*(char *)(DAT_0801eef0 + param_1 * 4 + param_2) == '\0') {
    if (*(char *)(DAT_0801eef4 + 0x1ac) == '\0') {
      if ((*(byte *)(DAT_0801eef4 + 0x16d) + 1) % 10 == (uint)*(byte *)(DAT_0801eef4 + 0x16c)) {
        *(char *)(DAT_0801eef4 + 0x16c) = *(char *)(DAT_0801eef4 + 0x16c) + '\x01';
        *(byte *)(DAT_0801eef4 + 0x16c) = *(byte *)(iVar1 + 0x16c) % 10;
      }
      *(char *)(DAT_0801eef4 + 0x16e + (uint)*(byte *)(DAT_0801eef4 + 0x16d) * 2) = (char)param_1;
      *(char *)(DAT_0801eef4 + (uint)*(byte *)(DAT_0801eef4 + 0x16d) * 2 + 0x16f) = (char)param_2;
      iVar1 = DAT_0801eef4;
      *(char *)(DAT_0801eef4 + 0x16d) = *(char *)(DAT_0801eef4 + 0x16d) + '\x01';
      *(byte *)(DAT_0801eef4 + 0x16d) = *(byte *)(iVar1 + 0x16d) % 10;
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
    }
  }
  else {
    *(undefined1 *)(DAT_0801eef0 + param_1 * 4 + param_2) = 0;
    uVar2 = 0;
  }
  return uVar2;
}


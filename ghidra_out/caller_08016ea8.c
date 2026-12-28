// FUN_08016ea8 @ 08016ea8

void FUN_08016ea8(uint param_1)

{
  undefined1 uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  undefined4 local_2c;
  undefined4 local_28;
  
  local_2c = 0;
  local_28 = 0;
  if (param_1 >> 0x18 == 0) {
    iVar2 = 0;
  }
  else {
    iVar2 = 0xf;
  }
  if ((*(char *)(DAT_08016fcc + 0x148) == '\x02') && (param_1 >> 0x18 == 0)) {
    iVar2 = iVar2 + 0xb;
  }
  param_1 = param_1 & 0xff;
  if (999 < param_1) {
    param_1 = 999;
  }
  if ((param_1 == 0) || (*(char *)(DAT_08016fcc + 0x1ac) == '\0')) {
    *DAT_08016fd0 = 0xffff;
    FUN_0801f248(0x2b,iVar2 + 0x5b,0x69,0x25,0);
    FUN_0801f290(0x50,iVar2 + 0x5f,0x123,0);
    FUN_0801f290(0x66,iVar2 + 0x68,0xd7,0);
  }
  else {
    FUN_080296d4(&local_2c,&LAB_08016fd4,param_1);
    uVar1 = FUN_0800023a(&local_2c);
    uVar3 = FUN_080105f8(&local_2c,uVar1);
    if (*DAT_08016fd0 != uVar3) {
      *DAT_08016fd0 = (ushort)uVar3;
      FUN_0801f248(0x2b,iVar2 + 0x5b,0x69,0x25,0);
    }
    uVar1 = FUN_0800023a(&local_2c);
    iVar4 = FUN_0801f3a4(0x2f,iVar2 + 0x5f,0x2d,&local_2c,uVar1,1);
    if (iVar4 != 0xffff) {
      FUN_0801f290(iVar4 + 2U & 0xffff,iVar2 + 0x67,0xd7,0);
    }
  }
  return;
}


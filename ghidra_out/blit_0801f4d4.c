
void FUN_0801f4d4(int param_1,int param_2,int param_3,int param_4,int param_5)

{
  uint uVar1;
  
  FUN_0801fd68(param_1,param_2,param_3,param_4);
  uVar1 = param_3 * param_4;
  param_1 = param_2 * 0x140 + param_1;
  while( true ) {
    if (uVar1 == 0) {
      return;
    }
    if (uVar1 < 0xe001) break;
    FUN_08024c48(param_5,param_1 + DAT_0801f548,0xe000);
    param_5 = param_5 + 0x1c000;
    uVar1 = uVar1 - 0xe000;
    param_1 = param_1 + 0xe000;
  }
  FUN_08024c48(param_5,param_1 + DAT_0801f548,uVar1 & 0xffff);
  return;
}


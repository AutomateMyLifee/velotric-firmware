// FUN_08016d24 @ 08016d24

void FUN_08016d24(uint param_1)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  if (DAT_08016db0 < param_1) {
    param_1 = DAT_08016db0;
  }
  FUN_0801f248(0xc5,0x79,0x74,0x1a,0);
  FUN_080296d4(&local_2c,&DAT_08016db4,param_1 / 10,param_1 % 10);
  uVar1 = FUN_0800023a(&local_2c);
  iVar2 = FUN_0801f3a4(0xc5,0x79,0x42,&local_2c,uVar1,1);
  if (iVar2 != 0xffff) {
    FUN_0801f290(iVar2 + 2U & 0xffff,0x81,0xd9,0);
  }
  return;
}


// FUN_080175c8 @ 080175c8

void FUN_080175c8(uint param_1)

{
  undefined1 uVar1;
  uint uVar2;
  int iVar3;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  if (DAT_08017674 < param_1) {
    param_1 = DAT_08017674;
  }
  FUN_080296d4(&local_2c,s__d__d_08017678,param_1 / 10,param_1 % 10);
  uVar1 = FUN_0800023a(&local_2c);
  uVar2 = FUN_080105f8(&local_2c,uVar1);
  if (*DAT_08017680 != uVar2) {
    *DAT_08017680 = (ushort)uVar2;
    FUN_0801f248(0xb,0x3c,0x8f,0x1a,0);
  }
  uVar1 = FUN_0800023a(&local_2c);
  iVar3 = FUN_0801f3a4(0xb,0x3c,0x74,&local_2c,uVar1,1);
  if (iVar3 != 0xffff) {
    FUN_0801f290(iVar3 + 2U & 0xffff,0x44,0xda,0);
  }
  return;
}


// FUN_08016c88 @ 08016c88

undefined8 FUN_08016c88(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 uVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 local_28;
  undefined4 local_24;
  
  local_28 = 0;
  local_24 = 0;
  uVar2 = param_1;
  if (DAT_08016d04 < param_1) {
    uVar2 = DAT_08016d04;
  }
  FUN_080296d4(&local_28,&DAT_08016d08,uVar2,param_4,param_1,param_2);
  uVar1 = FUN_0800023a(&local_28);
  uVar2 = FUN_080105f8(&local_28,uVar1);
  if (*DAT_08016d0c != uVar2) {
    *DAT_08016d0c = (ushort)uVar2;
    FUN_0801f248(0xc3,0x79,0x5c,0x19,0);
  }
  uVar2 = FUN_0800023a(&local_28);
  uVar2 = uVar2 & 0xff;
  uVar3 = 1;
  FUN_0801f3a4(0xc3,0x79,0x4b,&local_28);
  return CONCAT44(uVar3,uVar2);
}


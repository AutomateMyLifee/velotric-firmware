// FUN_08016bd4 @ 08016bd4

undefined8 FUN_08016bd4(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 uVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 local_28;
  undefined4 local_24;
  
  local_28 = 0;
  local_24 = 0;
  uVar3 = param_1;
  if (999 < param_1) {
    uVar3 = 999;
  }
  FUN_080296d4(&local_28,&DAT_08016c6c,uVar3,param_4,param_1,param_2);
  uVar1 = FUN_0800023a(&local_28);
  uVar3 = FUN_080105f8(&local_28,uVar1);
  if (*DAT_08016c70 != uVar3) {
    *DAT_08016c70 = (ushort)uVar3;
    FUN_0801f248(0x22,0x79,0x6e,0x1a,0);
  }
  uVar3 = FUN_0800023a(&local_28);
  uVar3 = uVar3 & 0xff;
  uVar4 = 1;
  iVar2 = FUN_0801f3a4(0x22,0x79,0x2d,&local_28);
  if (iVar2 != 0xffff) {
    FUN_0801f290(iVar2 + 2U & 0xffff,0x81,0xde,0);
  }
  return CONCAT44(uVar4,uVar3);
}


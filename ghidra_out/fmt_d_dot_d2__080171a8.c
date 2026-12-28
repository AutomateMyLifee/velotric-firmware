// FUN_080171a8 @ 080171a8

undefined8 FUN_080171a8(uint param_1,undefined4 param_2)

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
  if (9999 < param_1) {
    uVar3 = 9999;
  }
  FUN_080296d4(&local_28,s__d__d_08017250,uVar3 / 10,uVar3 % 10,param_1,param_2);
  uVar1 = FUN_0800023a(&local_28);
  uVar3 = FUN_080105f8(&local_28,uVar1);
  if (*DAT_08017258 != uVar3) {
    *DAT_08017258 = (ushort)uVar3;
    FUN_0801f248(0x1a,0x3c,0x7b,0x1a,0);
  }
  uVar3 = FUN_0800023a(&local_28);
  uVar3 = uVar3 & 0xff;
  uVar4 = 1;
  iVar2 = FUN_0801f3a4(0x1a,0x3c,0x42,&local_28);
  if (iVar2 != 0xffff) {
    FUN_0801f290(iVar2 + 2U & 0xffff,0x44,0xdb,0);
  }
  return CONCAT44(uVar4,uVar3);
}


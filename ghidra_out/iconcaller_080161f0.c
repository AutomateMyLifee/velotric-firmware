// FUN_080161f0 @ 080161f0

void FUN_080161f0(uint param_1)

{
  uint uVar1;
  undefined2 auStack_38 [14];
  
  uVar1 = (param_1 << 0x10) >> 0x18;
  FUN_080001a8(auStack_38,DAT_08016238,0x1c);
  if ((uVar1 < 7) && ((param_1 & 0xff) < 2)) {
    FUN_0801f290(0xf2,0x77,auStack_38[uVar1 * 2 + (param_1 & 0xff)],0);
  }
  return;
}


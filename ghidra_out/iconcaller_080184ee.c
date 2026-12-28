// FUN_080184ee @ 080184ee

void FUN_080184ee(ushort param_1)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  
  uVar3 = (uint)param_1;
  if (99 < uVar3) {
    uVar3 = 99;
  }
  uVar1 = (uVar3 % 100) / 10;
  FUN_0801f290(0xa8,0x76,0x139,0);
  FUN_0801f290(0xb2,0x62,uVar3 % 10 + 0x13a,0);
  FUN_0801f290(0x6b,0x2d,uVar1 * 2 + 0x124,0);
  FUN_0801f290(100,0x51,uVar1 * 2 + 0x125,0);
  if (uVar1 == 7) {
    uVar2 = 0;
  }
  else {
    uVar2 = 3;
  }
  FUN_0801f290(0xa2,0x2d,0x138,uVar2);
  return;
}


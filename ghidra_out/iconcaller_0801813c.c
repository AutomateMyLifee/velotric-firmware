// FUN_0801813c @ 0801813c

void FUN_0801813c(ushort param_1)

{
  undefined4 uVar1;
  
  if (9 < param_1) {
    param_1 = 9;
  }
  param_1 = param_1 & 0xff;
  FUN_0801f290(0x75,0x40,param_1 * 2 + 0x124,0);
  FUN_0801f290(0x6e,100,param_1 * 2 + 0x125,0);
  if (param_1 == 7) {
    uVar1 = 0;
  }
  else {
    uVar1 = 3;
  }
  FUN_0801f290(0xac,0x40,0x138,uVar1);
  return;
}


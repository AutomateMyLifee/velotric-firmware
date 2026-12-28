// FUN_08016388 @ 08016388

void FUN_08016388(uint param_1)

{
  uint uVar1;
  
  uVar1 = (param_1 << 0x10) >> 0x18;
  if ((uVar1 == 0) && ((param_1 & 0xff) != 0)) {
    FUN_0801f290(0xb3,7,0x155,0);
  }
  else if ((uVar1 == 0) || ((param_1 & 0xff) != 0)) {
    FUN_0801f290(0xb3,7,0x155,3);
  }
  else {
    FUN_0801f290(0xb3,7,0x160,0);
  }
  return;
}


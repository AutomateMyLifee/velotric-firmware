// FUN_08012ab4 @ 08012ab4

void FUN_08012ab4(uint param_1)

{
  uint uVar1;
  
  uVar1 = (param_1 << 0x10) >> 0x18;
  param_1 = param_1 & 0xff;
  if (uVar1 == 1) {
    if (param_1 == 1) {
      FUN_0801f290(0x50,0x3b,0x240,0);
    }
    else if (param_1 == 2) {
      FUN_0801f290(0x50,0x3b,0xfc,0);
    }
  }
  else if (uVar1 == 2) {
    if (param_1 == 1) {
      FUN_0801f290(0x50,0x3b,0x240,0);
      FUN_0801f290(0x50,0x65,0x241,0);
      FUN_0801f290(0xe6,0x65,0x245,0);
    }
    else if (param_1 == 2) {
      FUN_0801f290(0x50,0x3b,0xfc,0);
    }
  }
  else if (uVar1 == 3) {
    if (param_1 == 1) {
      FUN_0801f290(0x50,0x38,0x240,0);
    }
    else if (param_1 == 2) {
      FUN_0801f290(0x50,0x38,0xfc,0);
    }
  }
  return;
}


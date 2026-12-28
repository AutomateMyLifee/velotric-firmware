// FUN_08012b88 @ 08012b88

void FUN_08012b88(uint param_1)

{
  if (param_1 < 4) {
    param_1 = param_1 & 0xff;
    if (param_1 == 1) {
      FUN_0801f290(0x55,0x47,0x1f6,0);
      FUN_0801f290(0xeb,0x47,0x1f7,3);
    }
    else if (param_1 == 2) {
      FUN_0801f290(0x55,0x47,0x1f6,3);
      FUN_0801f290(0xeb,0x47,0x1f7,0);
    }
    else if (param_1 == 3) {
      FUN_0801f290(0x55,0x47,0x1f6,0);
      FUN_0801f290(0xeb,0x47,0x1f7,0);
    }
  }
  return;
}


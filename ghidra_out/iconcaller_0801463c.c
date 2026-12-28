// FUN_0801463c @ 0801463c

void FUN_0801463c(uint param_1)

{
  if ((param_1 < 4) && (param_1 != 0)) {
    param_1 = param_1 & 0xff;
    if (param_1 == 1) {
      FUN_0801f290(0x6f,0x33,0x1f6,0);
      FUN_0801f290(0xbe,0x33,0x1f7,3);
    }
    else if (param_1 == 2) {
      FUN_0801f290(0x6f,0x33,0x1f6,3);
      FUN_0801f290(0xbe,0x33,0x1f7,0);
    }
    else if (param_1 == 3) {
      FUN_0801f290(0x6f,0x33,0x1f6,0);
      FUN_0801f290(0xbe,0x33,0x1f7,0);
    }
  }
  return;
}


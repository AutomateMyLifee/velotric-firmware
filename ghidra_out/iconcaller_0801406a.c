// FUN_0801406a @ 0801406a

void FUN_0801406a(uint param_1)

{
  if ((param_1 & 0xff) == 1) {
    FUN_0801f290(0x50,0x3b,0x240,0);
    if ((param_1 << 0x10) >> 0x18 == 0) {
      FUN_0801f290(0x50,0x3b,0x243,0);
      FUN_0801f290(0xe6,0x3b,0x247,0);
    }
  }
  else if ((param_1 & 0xff) == 2) {
    FUN_0801f290(0x50,0x3b,0xfc,0);
  }
  return;
}


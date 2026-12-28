// FUN_08012058 @ 08012058

void FUN_08012058(uint param_1)

{
  if ((param_1 < 3) && (*(char *)(DAT_080120d4 + 0xc7e) == '\x03')) {
    FUN_0801f290(0x46,0x28,0x109,param_1 == 0);
    if ((param_1 & 0xff) == 1) {
      FUN_0801f290(0x50,0x61,0x105,0);
      FUN_0801f290(0xaa,0x61,0x108,0);
    }
    else if ((param_1 & 0xff) == 2) {
      FUN_0801f290(0x50,0x61,0x106,0);
      FUN_0801f290(0xaa,0x61,0x107,0);
    }
  }
  return;
}


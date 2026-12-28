// FUN_08013868 @ 08013868

void FUN_08013868(uint param_1)

{
  if ((param_1 < 3) && (*(char *)(DAT_080138cc + 0xb9e) == '\x01')) {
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


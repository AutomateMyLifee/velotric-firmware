// FUN_080138d0 @ 080138d0

void FUN_080138d0(int param_1)

{
  if (*(char *)(DAT_08013950 + 0xb9e) == '\0') {
    if (param_1 == 1) {
      FUN_0801f290(0x50,0x3b,0x240,0);
      FUN_0801f290(0x50,0x3b,0x243,0);
      FUN_0801f290(0xe6,0x3b,0x247,0);
    }
    else if (param_1 == 2) {
      FUN_0801f290(0x50,0x3b,0xfc,0);
    }
  }
  else if (*(char *)(DAT_08013950 + 0xb9e) == '\x01') {
    if (param_1 == 1) {
      FUN_0801f290(0x50,0x3b,0x240,0);
    }
    else if (param_1 == 2) {
      FUN_0801f290(0x50,0x3b,0xfc,0);
    }
  }
  return;
}


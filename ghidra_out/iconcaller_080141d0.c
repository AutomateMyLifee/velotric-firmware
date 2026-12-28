// FUN_080141d0 @ 080141d0

void FUN_080141d0(char param_1)

{
  if (param_1 == '\x01') {
    FUN_0801f290(0x50,0x3b,0x240,0);
    if (*(char *)(DAT_08014228 + 0xb95) == '\0') {
      FUN_0801f290(0x50,0x3b,0x243,0);
      FUN_0801f290(0xe6,0x3b,0x247,0);
    }
  }
  else if (param_1 == '\x02') {
    FUN_0801f290(0x50,0x3b,0xfc,0);
  }
  return;
}


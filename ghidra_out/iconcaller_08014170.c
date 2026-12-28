// FUN_08014170 @ 08014170

void FUN_08014170(char param_1)

{
  if (param_1 == '\x01') {
    FUN_0801f290(0x50,0x3b,0x240,0);
    if (*(char *)(DAT_080141cc + 0xb9c) == '\x01') {
      FUN_0801f290(0x50,0x3b,0x243,0);
      FUN_0801f290(0x151,0x3b,0x247,0);
    }
  }
  else if (param_1 == '\x02') {
    FUN_0801f290(0x50,0x3b,0xfc,0);
  }
  return;
}


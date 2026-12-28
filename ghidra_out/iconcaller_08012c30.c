// FUN_08012c30 @ 08012c30

void FUN_08012c30(char param_1)

{
  char cVar1;
  
  if (param_1 == '\x01') {
    FUN_0801f290(0x50,0x3b,0x240,0);
    cVar1 = *(char *)(DAT_08012cc0 + 0xbab);
    if (cVar1 == '\0') {
      FUN_0801f290(0x50,0x3b,0x244,0);
      FUN_0801f290(0xe6,0x3b,0x247,0);
    }
    else if ((cVar1 != '\x01') && (cVar1 == '\x02')) {
      FUN_0801f290(0x50,0x65,0x242,0);
      FUN_0801f290(0xe6,0x65,0x245,0);
    }
  }
  else if (param_1 == '\x02') {
    FUN_0801f290(0x50,0x3b,0xfc,0);
  }
  return;
}


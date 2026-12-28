// FUN_08011ed8 @ 08011ed8

void FUN_08011ed8(void)

{
  char cVar1;
  
  cVar1 = *(char *)(DAT_08011f18 + 0x1d9);
  if (*(char *)(DAT_08011f18 + 0x1da) == '\x05') {
    FUN_0801f290(0x2d,0x37,0x226,0);
  }
  if (cVar1 == '\x02') {
    FUN_0801f290(0xf,0x37,0x227,0);
  }
  return;
}


// FUN_0801c574 @ 0801c574

void FUN_0801c574(void)

{
  int iVar1;
  uint uVar2;
  undefined1 local_64 [8];
  undefined4 local_5c [18];
  
  FUN_080001a8(local_64,DAT_0801c624,0x50);
  iVar1 = DAT_0801c628;
  *(undefined1 *)(DAT_0801c628 + 0xb94) = 1;
  if (*(char *)(iVar1 + 0xb95) == '\0') {
    if (*(char *)(DAT_0801c628 + 0xb93) == '\0') {
      iVar1 = 2;
    }
    else {
      iVar1 = 0;
    }
  }
  else if (*(char *)(DAT_0801c628 + 0xb96) == '\0') {
    iVar1 = 3;
  }
  else {
    iVar1 = 1;
  }
  FUN_0801f290(0x14,0x28,499,0);
  for (uVar2 = 0; uVar2 < 3; uVar2 = uVar2 + 1 & 0xff) {
    FUN_0801fb04(local_64[uVar2 + iVar1 * 0x14],local_64[uVar2 + iVar1 * 0x14 + 3],
                 local_5c[iVar1 * 5 + uVar2],0xffff,0x738e,DAT_0801c62c);
  }
  FUN_08027bd8(2,10000,DAT_0801c630,0xffffffff,1,1);
  return;
}



void FUN_0801ee08(void)

{
  uint uVar1;
  uint uVar2;
  
  for (uVar1 = 0; uVar1 < 9; uVar1 = uVar1 + 1 & 0xff) {
    for (uVar2 = 0; uVar2 < 4; uVar2 = uVar2 + 1 & 0xff) {
      *(undefined4 *)(DAT_0801ee3c + uVar1 * 0x28 + 8 + uVar2 * 4) = DAT_0801ee38;
    }
  }
  return;
}


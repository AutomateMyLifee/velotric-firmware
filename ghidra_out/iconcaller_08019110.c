// FUN_08019110 @ 08019110

void FUN_08019110(void)

{
  int iVar1;
  undefined4 in_r3;
  uint uVar2;
  uint uVar3;
  
  uVar2 = 0;
  if (*(char *)(DAT_08019210 + 0x1df) != '\0') {
    for (uVar3 = 0; uVar3 < 4; uVar3 = uVar3 + 1 & 0xff) {
      for (uVar2 = 0;
          (uVar2 < 4 &&
          (*(char *)(DAT_08019214 + uVar2) == *(char *)(DAT_08019218 + uVar3 * 0xd + uVar2)));
          uVar2 = uVar2 + 1 & 0xff) {
      }
      if (uVar2 == 4) break;
    }
    FUN_0801f248(0,0,0x140,0xaa,0,in_r3);
    iVar1 = DAT_08019210;
    if (uVar2 == 4) {
      *(undefined1 *)(DAT_08019210 + 0x1e0) = 0;
      *(undefined1 *)(iVar1 + 0x1df) = 0;
      *(undefined1 *)(DAT_0801921c + 0xba2) = 0;
      FUN_0801a3bc(0x90);
      FUN_0801a3bc(0x91);
      FUN_0801a3bc(0x92);
      FUN_0801a3bc(0x52);
      *(undefined1 *)(DAT_0801921c + 0xb9d) = 0;
      iVar1 = DAT_08019210;
      *(undefined1 *)(DAT_08019210 + 299) = 1;
      *(undefined1 *)(iVar1 + 0x132) = 5;
      FUN_080079a0(0xb2,5,1);
      *(undefined1 *)(DAT_0801921c + 0xba4) = 1;
      FUN_0801ee08();
      FUN_08027bd8(2,1000,DAT_08019220,1,1,1);
      FUN_08021214(1);
    }
    else {
      FUN_0801f290(0x72,0x27,0x15f,0);
      FUN_0801fb04(0x42,0x84,s_This_card_not_bound_08019228,0xf9c8,0,DAT_08019224);
    }
    *(undefined1 *)(DAT_08019210 + 0x1df) = 0;
  }
  return;
}


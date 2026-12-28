
void forced_801eb20(void)

{
  int iVar1;
  uint uVar2;
  ushort *puVar3;
  uint uVar4;
  byte *pbVar5;
  
  for (uVar2 = 0; uVar2 < 9; uVar2 = uVar2 + 1 & 0xff) {
    pbVar5 = (byte *)(DAT_0801ec00 + uVar2 * 0x28);
    puVar3 = (ushort *)(pbVar5 + (uint)*pbVar5 * 2 + 2);
    uVar4 = *puVar3 & 0xffff7fff;
    if ((*puVar3 & 0x8000) == 0) {
      if (uVar4 == 1) {
        FUN_0801ee40(uVar2,0);
        *puVar3 = *puVar3 & 0x8000;
      }
      else if (uVar4 != 1 && (*puVar3 & 0x7fff) != 0) {
        if ((uint)*(ushort *)(DAT_0801ec04 + uVar2 * 2) == uVar4 * 10) {
          FUN_0801ee40(uVar2,2);
          if ((((uVar2 == 3) || (uVar2 == 2)) || (uVar2 == 0)) ||
             (((uVar2 == 1 || (uVar2 == 4)) || (uVar2 == 5)))) {
            FUN_0801edf8(uVar2,1);
          }
          *puVar3 = *puVar3 + 1;
        }
        else {
          iVar1 = (uint)*(ushort *)(DAT_0801ec04 + uVar2 * 2) +
                  (uint)*(ushort *)(DAT_0801ec08 + uVar2 * 2);
          if (iVar1 == uVar4 * 10 || (int)(iVar1 + uVar4 * -10) < 0 != SBORROW4(iVar1,uVar4 * 10)) {
            FUN_0801ee40(uVar2,3);
            *puVar3 = *puVar3 & 0x8000;
            *puVar3 = *(ushort *)(DAT_0801ec04 + uVar2 * 2) / 10 + 1 + *puVar3;
          }
        }
      }
    }
    else if (uVar4 == 1) {
      FUN_0801ee40(uVar2,1);
      *puVar3 = *puVar3 & 0x8000;
    }
  }
  return;
}


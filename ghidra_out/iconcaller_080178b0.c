// FUN_080178b0 @ 080178b0

void FUN_080178b0(uint param_1)

{
  ushort *puVar1;
  int iVar2;
  uint uVar3;
  undefined4 local_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 local_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  
  local_1c = *DAT_080179b0;
  uStack_18 = DAT_080179b0[1];
  uStack_14 = DAT_080179b0[2];
  local_28 = DAT_080179b0[3];
  uStack_24 = DAT_080179b0[4];
  uStack_20 = DAT_080179b0[5];
  if (*DAT_080179b4 == '\f') {
    if (*DAT_080179b8 == 0xffff) {
      *DAT_080179b8 = (ushort)param_1;
      *(undefined2 *)((int)&local_28 + param_1 * 2) = 0x220;
      for (uVar3 = 0; uVar3 < 6; uVar3 = uVar3 + 1 & 0xff) {
        FUN_0801f290(*(undefined2 *)((int)&local_1c + uVar3 * 2),0x9c,
                     *(undefined2 *)((int)&local_28 + uVar3 * 2),0);
      }
    }
    else {
      if (param_1 != *DAT_080179b8) {
        *DAT_080179b8 = (ushort)param_1;
        *DAT_080179bc = 0;
      }
      *(ushort *)((int)&local_28 + param_1 * 2) = 0x225 - *DAT_080179bc;
      if (param_1 == 0) {
        iVar2 = 5;
      }
      else {
        iVar2 = param_1 - 1;
      }
      *(ushort *)((int)&local_28 + iVar2 * 2) = *DAT_080179bc + 0x220;
      for (uVar3 = 0; puVar1 = DAT_080179bc, uVar3 < 6; uVar3 = uVar3 + 1 & 0xff) {
        FUN_0801f290(*(undefined2 *)((int)&local_1c + uVar3 * 2),0x9c,
                     *(undefined2 *)((int)&local_28 + uVar3 * 2),0);
      }
      *DAT_080179bc = *DAT_080179bc + 1;
      if (*puVar1 < 6) {
        FUN_08027bd8(0x32,0x28,0x80178b1,*(undefined1 *)(DAT_080179c0 + 0xb60),1,1);
      }
      else {
        *puVar1 = 0;
        FUN_08027e2c(0x32);
      }
    }
  }
  else {
    FUN_08027e2c(0x32,DAT_080179b0[4],DAT_080179b0[5],&local_1c);
  }
  return;
}


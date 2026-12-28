
void FUN_080179c4(uint param_1)

{
  ushort uVar1;
  byte bVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 uStack_2c;
  uint local_28;
  
  iVar5 = 10;
  uVar6 = (param_1 & 0xffff) - DAT_08017ac8 * ((param_1 & 0xffff) / DAT_08017ac8);
  uVar1 = *(ushort *)(DAT_08017acc + 0x620);
  uVar3 = (param_1 << 8) >> 0x18;
  local_28 = param_1 >> 0x18;
  uStack_2c = DAT_08017ad0[3];
  local_38 = *DAT_08017ad0;
  local_34 = DAT_08017ad0[1];
  local_30 = DAT_08017ad0[2];
  if (uVar1 < uVar6) {
    uVar6 = (uint)uVar1;
  }
  bVar2 = (byte)(param_1 >> 0x10);
  if (uVar3 == 0) {
    FUN_08017adc();
    if (*DAT_08017ad4 != 0) {
      *DAT_08017ad4 = bVar2;
    }
  }
  else {
    if (10 < *(ushort *)(DAT_08017acc + 0x40)) {
      iVar5 = 0x32;
      local_38 = CONCAT22(0x279,(short)*DAT_08017ad0);
      local_34 = 0x35b0320;
      local_30 = 0x39602e5;
    }
    uVar6 = (uVar6 * iVar5) / (uint)uVar1;
    uVar4 = uVar6 & 0xff;
    if ((uVar4 == *DAT_08017ad8) && (uVar3 == *DAT_08017ad4)) {
      if (*(char *)(DAT_08017acc + 0x1c9) == '\0') {
        return;
      }
      *(undefined1 *)(DAT_08017acc + 0x1c9) = 0;
      FUN_08017adc();
    }
    else {
      if (uVar4 != *DAT_08017ad8) {
        *DAT_08017ad8 = (byte)uVar6;
      }
      if (uVar3 != *DAT_08017ad4) {
        *DAT_08017ad4 = bVar2;
      }
    }
    switch(uVar3) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
      FUN_08017b28(uVar4,*(undefined2 *)((int)&local_38 + uVar3 * 2),iVar5);
    }
  }
  return;
}


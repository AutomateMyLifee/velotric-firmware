// FUN_080146bc @ 080146bc

/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_080146bc(uint param_1)

{
  ushort uVar1;
  undefined2 uVar2;
  short sVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  undefined4 uVar10;
  uint local_4c;
  uint uStack_48;
  undefined4 local_44;
  undefined4 uStack_40;
  uint local_3c;
  uint uStack_38;
  undefined4 local_34;
  uint local_30;
  undefined4 local_2c;
  uint local_28;
  
  local_2c = *DAT_08014940;
  local_28 = DAT_08014940[1];
  local_34._0_2_ = 0;
  local_34._2_2_ = 0;
  local_30 = 0;
  local_3c = DAT_08014940[4];
  local_44 = DAT_08014940[2];
  uVar4 = local_44;
  uStack_40 = DAT_08014940[3];
  uVar5 = uStack_40;
  uVar6 = local_3c;
  uStack_38 = DAT_08014940[5];
  local_4c = DAT_08014940[6];
  uStack_48 = DAT_08014940[7];
  uVar8 = param_1 >> 0x18;
  uVar7 = (param_1 << 8) >> 0x18;
  param_1 = param_1 & 0xff;
  uVar9 = param_1 - uVar7 & 0xff;
  local_44._2_2_ = (ushort)(DAT_08014940[2] >> 0x10);
  uStack_40._2_2_ = (short)(DAT_08014940[3] >> 0x10);
  if (uVar7 == 1) {
    if (param_1 == 3) {
      local_34._0_2_ = local_44._2_2_;
      local_34._2_2_ = uStack_40._2_2_ + 1;
      local_30 = local_3c & 0xffff;
    }
    else if (param_1 == 4) {
      local_34._0_2_ = local_44._2_2_;
      local_34._2_2_ = uStack_40._2_2_;
      local_30 = (uint)(ushort)((short)local_3c + 1);
    }
    else if (param_1 == 1) {
      local_34._0_2_ = local_44._2_2_ + 1;
      local_34._2_2_ = uStack_40._2_2_;
      local_30 = local_3c & 0xffff;
    }
  }
  else if (uVar7 == 2) {
    local_34 = (uint)local_44._2_2_;
    local_34._0_2_ = local_44._2_2_;
    local_34._2_2_ = uStack_40._2_2_;
    local_30 = local_3c & 0xffff;
    *(short *)((int)&local_34 + uVar9 * 2) = *(short *)((int)&local_34 + uVar9 * 2) + 1;
  }
  else {
    uVar1 = *(ushort *)((int)&local_44 + uVar7 * 2);
    local_34 = (uint)uVar1;
    local_34._0_2_ = uVar1;
    local_34._2_2_ = *(short *)((int)&local_44 + (uVar7 + 1) * 2);
    local_30 = (uint)*(ushort *)((int)&local_44 + (uVar7 + 2) * 2);
    *(short *)((int)&local_34 + uVar9 * 2) = *(short *)((int)&local_34 + uVar9 * 2) + 1;
  }
  local_44 = uVar4;
  uStack_40 = uVar5;
  local_3c = uVar6;
  if (uVar7 == 1) {
    uVar1 = local_44._2_2_;
    if (uVar8 == 0) {
      uVar1 = (ushort)local_34;
    }
    FUN_0801f290(local_2c & 0xffff,0x26,uVar1,0);
    sVar3 = local_34._2_2_;
    if (uVar8 != 0) {
      sVar3 = uStack_40._2_2_;
    }
    FUN_0801f290(local_2c._2_2_,0x26,sVar3,0);
    if (uVar8 == 0) {
      uVar2 = (undefined2)local_30;
    }
    else {
      uVar2 = (short)local_3c;
    }
    FUN_0801f290(local_28 & 0xffff,0x26,uVar2,0);
  }
  else if (uVar7 == 2) {
    uVar1 = local_44._2_2_;
    if (uVar8 == 0) {
      uVar1 = (ushort)local_34;
    }
    FUN_0801f290(local_2c & 0xffff,0x26,uVar1,0);
    sVar3 = local_34._2_2_;
    if (uVar8 != 0) {
      sVar3 = uStack_40._2_2_;
    }
    FUN_0801f290(local_2c._2_2_,0x26,sVar3,0);
    if (uVar8 == 0) {
      uVar2 = (undefined2)local_30;
    }
    else {
      uVar2 = (short)local_3c;
    }
    FUN_0801f290(local_28 & 0xffff,0x26,uVar2,0);
  }
  else {
    uVar1 = (ushort)local_34;
    if (uVar8 != 0) {
      uVar1 = *(ushort *)((int)&local_44 + uVar7 * 2);
    }
    FUN_0801f290(local_2c & 0xffff,0x26,uVar1,0);
    sVar3 = local_34._2_2_;
    if (uVar8 != 0) {
      sVar3 = *(short *)((int)&local_44 + (uVar7 + 1) * 2);
    }
    FUN_0801f290(local_2c._2_2_,0x26,sVar3,0);
    if (uVar8 == 0) {
      uVar2 = (undefined2)local_30;
    }
    else {
      uVar2 = *(undefined2 *)((int)&local_44 + (uVar7 + 2) * 2);
    }
    FUN_0801f290(local_28 & 0xffff,0x26,uVar2,0);
  }
  if ((uVar7 == 1) && ((param_1 == 3 || (param_1 == 4)))) {
    uVar9 = uVar9 - 1 & 0xff;
  }
  if (uVar8 == 0) {
    uVar10 = 3;
  }
  else {
    uVar10 = 0;
  }
  FUN_0801f290(*(short *)((int)&local_2c + uVar9 * 2) + (short)*(char *)((int)&local_4c + param_1),
               0x3a,*(short *)((int)&local_34 + uVar9 * 2) + 1,uVar10);
  return;
}


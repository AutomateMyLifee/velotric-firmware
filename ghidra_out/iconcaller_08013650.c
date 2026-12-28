// FUN_08013650 @ 08013650

void FUN_08013650(uint param_1)

{
  undefined4 uVar1;
  uint uVar2;
  uint uVar3;
  undefined4 local_34;
  undefined4 local_30 [3];
  undefined4 local_24;
  undefined4 local_20 [3];
  
  uVar2 = (param_1 << 8) >> 0x18;
  uVar3 = (param_1 << 0x10) >> 0x18;
  param_1 = param_1 & 0xff;
  local_20[0] = *DAT_08013778;
  local_20[1] = DAT_08013778[1];
  local_20[2] = DAT_08013778[2];
  local_24 = DAT_0801377c;
  local_30[0] = DAT_08013778[3];
  local_30[1] = DAT_08013778[4];
  local_30[2] = DAT_08013778[5];
  local_34 = DAT_0801377c;
  if ((uVar2 == 0) || (uVar2 == 1)) {
    if (uVar2 == 0) {
      uVar1 = 0xfe20;
    }
    else {
      uVar1 = 0;
    }
    FUN_0801f248(0xb8,0x32,0x5a,0x14,uVar1);
    if (uVar2 == 1) {
      uVar1 = 0xfe20;
    }
    else {
      uVar1 = 0;
    }
    FUN_0801f248(0xb8,0x50,0x5a,0x14,uVar1);
    if (uVar2 == 0) {
      uVar1 = 0xfe20;
    }
    else {
      uVar1 = 0;
    }
    FUN_0801fb04(*(byte *)((int)local_20 + (uVar3 - 4)) + 0xb8,0x32,local_20[uVar3],0xffff,uVar1,
                 DAT_08013780);
    if (uVar2 == 1) {
      uVar1 = 0xfe20;
    }
    else {
      uVar1 = 0;
    }
    FUN_0801fb04(*(byte *)((int)&local_34 + param_1) + 0xb8,0x50,local_30[param_1],0xffff,uVar1,
                 DAT_08013780);
    if (uVar2 == 0) {
      if (uVar3 == 1) {
        uVar1 = 6;
      }
      else {
        uVar1 = 0;
      }
      FUN_0801f290(0xa6,0x34,1,uVar1);
      if (uVar3 == 2) {
        uVar1 = 6;
      }
      else {
        uVar1 = 0;
      }
      FUN_0801f290(0x118,0x34,2,uVar1);
    }
    else {
      if (param_1 == 1) {
        uVar1 = 6;
      }
      else {
        uVar1 = 0;
      }
      FUN_0801f290(0xa6,0x51,1,uVar1);
      if (param_1 == 2) {
        uVar1 = 6;
      }
      else {
        uVar1 = 0;
      }
      FUN_0801f290(0x118,0x51,2,uVar1);
    }
  }
  return;
}


// FUN_08013a44 @ 08013a44

void FUN_08013a44(int param_1,int param_2,int param_3,int param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  if (param_1 == 0) {
    return;
  }
  if (param_2 != 1) {
    if (param_2 != 2) {
      if (param_2 != 3) {
        return;
      }
      if (param_3 == 0) {
        uVar1 = 0;
      }
      else {
        uVar1 = 0xfe20;
      }
      FUN_0801f248(0x14,0x68,0x118,0x1e,uVar1,param_4);
      if (param_3 == 0) {
        FUN_0801f290(0x1e,0x6e,0x15c,0);
      }
      else {
        if (param_4 == 0) {
          uVar1 = 0x15d;
        }
        else {
          uVar1 = 0x15e;
        }
        FUN_0801f290(0x1e,0x6e,uVar1,0);
      }
      if (param_3 == 0) {
        uVar1 = 0;
      }
      else {
        uVar1 = 0xfe20;
        if (param_4 != 0) {
          uVar2 = 0xffff;
          goto LAB_08013ba8;
        }
      }
      uVar2 = 0x8cf3;
LAB_08013ba8:
      FUN_0801fb04(0x3d,0x6d,param_1,uVar2,uVar1,DAT_08013bc0);
      return;
    }
    if (param_3 == 0) {
      uVar1 = 0;
    }
    else {
      uVar1 = 0xfe20;
    }
    FUN_0801f248(0x14,0x4a,0x118,0x1e,uVar1,param_4);
    if (param_3 == 0) {
      FUN_0801f290(0x1e,0x50,0x15c,0);
    }
    else {
      if (param_4 == 0) {
        uVar1 = 0x15d;
      }
      else {
        uVar1 = 0x15e;
      }
      FUN_0801f290(0x1e,0x50,uVar1,0);
    }
    if (param_3 == 0) {
      uVar1 = 0;
    }
    else {
      uVar1 = 0xfe20;
      if (param_4 != 0) {
        uVar2 = 0xffff;
        goto LAB_08013b36;
      }
    }
    uVar2 = 0x8cf3;
LAB_08013b36:
    FUN_0801fb04(0x3d,0x4f,param_1,uVar2,uVar1,DAT_08013bc0);
    return;
  }
  if (param_3 == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = 0xfe20;
  }
  FUN_0801f248(0x14,0x2c,0x118,0x1e,uVar1,param_4);
  if (param_3 == 0) {
    FUN_0801f290(0x1e,0x32,0x15c,0);
  }
  else {
    if (param_4 == 0) {
      uVar1 = 0x15d;
    }
    else {
      uVar1 = 0x15e;
    }
    FUN_0801f290(0x1e,0x32,uVar1,0);
  }
  if (param_3 == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = 0xfe20;
    if (param_4 != 0) {
      uVar2 = 0xffff;
      goto LAB_08013ac6;
    }
  }
  uVar2 = 0x8cf3;
LAB_08013ac6:
  FUN_0801fb04(0x3d,0x31,param_1,uVar2,uVar1,DAT_08013bc0);
  return;
}



uint FUN_0801f3a4(uint param_1,int param_2,int param_3,int param_4,int param_5,int param_6)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint local_40;
  
  if ((param_4 == 0) || (param_5 == 0)) {
    uVar1 = 0xffff;
  }
  else if ((param_2 < 0xaa) && ((int)param_1 < 0x140)) {
    iVar2 = FUN_080105f8(param_4,param_5);
    if (param_6 == 1) {
      if (iVar2 < param_3) {
        iVar2 = (param_3 - iVar2) / 2;
      }
      else {
        iVar2 = 0;
      }
      local_40 = iVar2 + param_1 & 0xffff;
    }
    else {
      local_40 = param_1;
      if (param_6 == 2) {
        if (iVar2 < param_3) {
          iVar2 = param_3 - iVar2;
        }
        else {
          iVar2 = 0;
        }
        local_40 = iVar2 + param_1 & 0xffff;
      }
    }
    uVar3 = 0;
    uVar1 = local_40;
    while (((int)uVar3 < param_5 && ((int)local_40 < (int)(param_1 + param_3)))) {
      iVar2 = FUN_0801f5a0(local_40,param_2,*(undefined1 *)(param_4 + uVar3));
      if (iVar2 != 0xffff) {
        FUN_0801f604(local_40,param_2,*(undefined1 *)(param_4 + uVar3));
        uVar1 = iVar2 + local_40 & 0xffff;
        local_40 = iVar2 + local_40 & 0xffff;
      }
      uVar3 = uVar3 + 1 & 0xff;
    }
  }
  else {
    uVar1 = 0xffff;
  }
  return uVar1;
}


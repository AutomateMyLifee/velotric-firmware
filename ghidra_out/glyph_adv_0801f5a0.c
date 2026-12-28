// FUN_0801f5a0 @ 0801f5a0

undefined2 FUN_0801f5a0(int param_1,int param_2,int param_3)

{
  undefined2 uVar1;
  
  uVar1 = 0xffff;
  if ((param_2 < 0xaa) && (param_1 < 0x140)) {
    if (param_3 == 0x2e) {
      uVar1 = *(undefined2 *)(DAT_0801f600 + 0x11a);
    }
    else if (param_3 == 0x20) {
      uVar1 = *(undefined2 *)(DAT_0801f600 + 0x104);
    }
    else if (param_3 == 0x2d) {
      uVar1 = *(undefined2 *)(DAT_0801f600 + 0x244);
    }
    else if (param_3 == 0x3a) {
      uVar1 = *(undefined2 *)(DAT_0801f600 + 0x118);
    }
    else if ((param_3 < 0x3a) && (0x2f < param_3)) {
      uVar1 = *(undefined2 *)(DAT_0801f600 + (param_3 + 0x52) * 2);
    }
  }
  else {
    uVar1 = 0xffff;
  }
  return uVar1;
}


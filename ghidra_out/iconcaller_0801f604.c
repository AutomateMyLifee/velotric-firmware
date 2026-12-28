// FUN_0801f604 @ 0801f604

void FUN_0801f604(int param_1,int param_2,int param_3)

{
  if ((param_2 < 0xab) && (param_1 < 0x141)) {
    if (param_3 == 0x2e) {
      FUN_0801f290(param_1,param_2,0x8d,0);
    }
    else if (param_3 == 0x20) {
      FUN_0801f290(param_1,param_2,0x83,3);
    }
    else if (param_3 == 0x2d) {
      FUN_0801f290(param_1,param_2,0x122,0);
    }
    else if (param_3 == 0x3a) {
      FUN_0801f290(param_1,param_2,0x8c,0);
    }
    else if ((param_3 < 0x3a) && (0x2f < param_3)) {
      FUN_0801f290(param_1,param_2,param_3 + 0x52U & 0xffff,0);
    }
  }
  return;
}


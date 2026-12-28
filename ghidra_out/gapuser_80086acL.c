
int FUN_080086ac(uint param_1,int param_2,int param_3,int param_4,int param_5,int param_6)

{
  int iVar1;
  uint uVar2;
  int aiStack_7c [24];
  
  FUN_080001a8(aiStack_7c,DAT_08008748,0x60);
  iVar1 = FUN_0802ab50(param_1);
  param_6 = (aiStack_7c[iVar1 * 0xc + param_2 + -1] + param_3 + -1) * 0x15180 +
            (param_1 - 0x7b2) * 0x1e13380 + param_4 * 0xe10 + param_5 * 0x3c + param_6;
  for (uVar2 = 0x7b2; uVar2 < param_1; uVar2 = uVar2 + 1) {
    iVar1 = FUN_0802ab50(uVar2);
    if (iVar1 != 0) {
      param_6 = param_6 + DAT_0800874c;
    }
  }
  return param_6;
}


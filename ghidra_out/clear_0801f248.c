
void FUN_0801f248(undefined4 param_1,undefined4 param_2,int param_3,int param_4,undefined2 param_5)

{
  uint uVar1;
  
  if ((param_3 < 0x141) && (param_4 < 0xab)) {
    FUN_0801fd68(param_2,param_1,param_4,param_3);
    for (uVar1 = 0; uVar1 < (uint)(param_3 * param_4); uVar1 = uVar1 + 1) {
      *DAT_0801f28c = param_5;
    }
  }
  return;
}


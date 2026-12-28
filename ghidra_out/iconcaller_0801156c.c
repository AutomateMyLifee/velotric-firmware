// FUN_0801156c @ 0801156c

void FUN_0801156c(uint param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  uint uVar2;
  uint uVar3;
  
  if (param_1 < 0x65) {
    uVar2 = (param_1 % 1000) % 100;
    uVar3 = (param_1 * 0xc4) / 100 & 0xffff;
    if (*DAT_08011650 < uVar3) {
      FUN_0801f248(0x3e,0x32,uVar3,0x14,0x2e8b);
      param_3 = 0;
      FUN_0801f248(uVar3 + 0x3e & 0xffff,0x32,0xc4 - uVar3 & 0xffff,0x14,0);
    }
    FUN_0801f290(0xae,0x5a,0x4c,0,param_3);
    FUN_0801f290(0x9e,0x5a,uVar2 % 10 + 0x40,0);
    if (param_1 < 10) {
      uVar1 = 3;
    }
    else {
      uVar1 = 0;
    }
    FUN_0801f290(0x8e,0x5a,uVar2 / 10 + 0x40,uVar1,param_3);
    if (param_1 < 100) {
      uVar1 = 3;
    }
    else {
      uVar1 = 0;
    }
    FUN_0801f290(0x7e,0x5a,(param_1 % 1000) / 100 + 0x40,uVar1,param_3);
  }
  return;
}


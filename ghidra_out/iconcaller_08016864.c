// FUN_08016864 @ 08016864

void FUN_08016864(uint param_1)

{
  undefined4 uVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  
  uVar3 = 0;
  uVar4 = 0;
  uVar2 = param_1 & 0xffff;
  if (99 < uVar2) {
    uVar2 = 99;
  }
  if ((uVar2 == 0) && (param_1 >> 0x18 == 0)) {
    FUN_0801f290(0x4c,0x83,0xb4,3,0,0);
    FUN_0801f290(0x41,0x83,0xb4,3);
    FUN_0801f290(0x36,0x83,0xb4,3);
    FUN_0801f290(0x4c,0x83,100,0);
  }
  else {
    FUN_0801f290(0x4c,0x83,100,3,0,0);
    FUN_0801f290(0x4c,0x83,uVar2 % 10 + 0xb4,0);
    if (uVar2 < 10) {
      uVar1 = 3;
    }
    else {
      uVar1 = 0;
    }
    FUN_0801f290(0x41,0x83,(uVar2 % 100) / 10 + 0xb4,uVar1,uVar3,uVar4);
    if (uVar2 < 100) {
      uVar1 = 3;
    }
    else {
      uVar1 = 0;
    }
    FUN_0801f290(0x36,0x83,(uVar2 % 1000) / 100 + 0xb4,uVar1,uVar3,uVar4);
  }
  if ((uVar2 == 0) && (param_1 >> 0x18 == 0)) {
    uVar3 = 0xdd;
  }
  else {
    uVar3 = 0xdc;
  }
  FUN_0801f290(0x58,0x83,uVar3,0);
  return;
}


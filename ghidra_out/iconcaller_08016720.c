// FUN_08016720 @ 08016720

void FUN_08016720(uint param_1)

{
  undefined4 uVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  
  uVar3 = 0;
  uVar4 = 0;
  uVar2 = param_1 & 0xffff;
  if ((uVar2 == 0) && (param_1 >> 0x18 == 0)) {
    FUN_0801f290(0x4b,0x61,0x82,3,0,0);
    FUN_0801f290(0x39,0x61,0x82,3);
    FUN_0801f290(0x27,0x61,0x82,3);
    FUN_0801f290(0x15,0x61,0x82,3);
    FUN_0801f290(0x4b,0x61,0x8e,0);
  }
  else {
    if (9999 < uVar2) {
      uVar2 = 9999;
    }
    FUN_0801f290(0x4b,0x61,uVar2 % 10 + 0x82,0,0,0);
    if (uVar2 < 10) {
      uVar1 = 3;
    }
    else {
      uVar1 = 0;
    }
    FUN_0801f290(0x39,0x61,(uVar2 % 100) / 10 + 0x82,uVar1,uVar3,uVar4);
    if (uVar2 < 100) {
      uVar1 = 3;
    }
    else {
      uVar1 = 0;
    }
    FUN_0801f290(0x27,0x61,(uVar2 % 1000) / 100 + 0x82,uVar1,uVar3,uVar4);
    if (uVar2 < 1000) {
      uVar1 = 3;
    }
    else {
      uVar1 = 0;
    }
    FUN_0801f290(0x15,0x61,(uVar2 % 10000) / 1000 + 0x82,uVar1,uVar3,uVar4);
  }
  if ((uVar2 == 0) && (param_1 >> 0x18 == 0)) {
    uVar3 = 0xbe;
  }
  else {
    uVar3 = 0xb3;
  }
  FUN_0801f290(0x43,0x3f,uVar3,0);
  return;
}


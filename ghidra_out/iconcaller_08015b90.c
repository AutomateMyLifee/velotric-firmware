// FUN_08015b90 @ 08015b90

void FUN_08015b90(uint param_1)

{
  undefined4 uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar3 = (param_1 << 8) >> 0x18;
  uVar2 = (param_1 << 0x10) >> 0x18;
  if (uVar3 == 0) {
    if ((param_1 & 0xff) == 0) {
      uVar1 = 0x212;
    }
    else {
      uVar1 = 0x215;
    }
    FUN_0801f290(0xe4,0x32,uVar1,0);
    if (uVar2 == 0) {
      uVar1 = 0x211;
    }
    else {
      uVar1 = 0x214;
    }
    FUN_0801f290(0xe4,0x50,uVar1,0);
  }
  else if (uVar3 == 1) {
    if ((param_1 & 0xff) == 0) {
      uVar1 = 0x211;
    }
    else {
      uVar1 = 0x214;
    }
    FUN_0801f290(0xe4,0x32,uVar1,0);
    if (uVar2 == 0) {
      uVar1 = 0x212;
    }
    else {
      uVar1 = 0x215;
    }
    FUN_0801f290(0xe4,0x50,uVar1,0);
  }
  return;
}


// FUN_08013f7c @ 08013f7c

void FUN_08013f7c(uint param_1)

{
  undefined4 uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  uVar4 = param_1 & 0xff;
  uVar2 = (param_1 << 8) >> 0x18;
  uVar3 = (param_1 << 0x10) >> 0x18;
  if (uVar4 != 0) {
    if (uVar4 == 1) {
      FUN_0801f290(0x14,0x1e,0x252,0);
      if (uVar2 == 1) {
        uVar1 = 0x10c;
      }
      else {
        uVar1 = 0x10d;
      }
      FUN_0801f290(0x50,0x6a,uVar1,0);
      if (uVar2 == 1) {
        uVar1 = 0x112;
      }
      else {
        uVar1 = 0x111;
      }
      FUN_0801f290(0xa7,0x6a,uVar1,0);
    }
    else if (uVar4 == 2) {
      FUN_0801f290(0x14,0x1e,0x2a,0);
      if (uVar2 == 0) {
        uVar1 = 0x10c;
      }
      else {
        uVar1 = 0x10d;
      }
      FUN_0801f290(0x50,0x6a,uVar1,0);
      if (uVar2 == 0) {
        uVar1 = 0x10b;
      }
      else {
        uVar1 = 0x10a;
      }
      FUN_0801f290(0xa7,0x6a,uVar1,0);
    }
    else if (uVar4 == 3) {
      FUN_0801f290(0x14,0x1e,0x229,0);
      if (uVar3 == 0) {
        uVar1 = 0x106;
      }
      else {
        uVar1 = 0x105;
      }
      FUN_0801f290(0x50,0x6a,uVar1,0);
      if (uVar3 == 1) {
        uVar1 = 0x108;
      }
      else {
        uVar1 = 0x107;
      }
      FUN_0801f290(0xa7,0x6a,uVar1,0);
    }
  }
  return;
}


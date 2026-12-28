// FUN_08014f20 @ 08014f20

void FUN_08014f20(uint param_1)

{
  undefined4 uVar1;
  
  if ((param_1 << 0x10) >> 0x18 != 0) {
    FUN_0801f290(0x46,0x28,0x109,0);
    if ((param_1 & 0xff) == 0) {
      uVar1 = 0x106;
    }
    else {
      uVar1 = 0x105;
    }
    FUN_0801f290(0x50,0x61,uVar1,0);
    if ((param_1 & 0xff) == 0) {
      uVar1 = 0x107;
    }
    else {
      uVar1 = 0x108;
    }
    FUN_0801f290(0xaa,0x61,uVar1,0);
  }
  return;
}


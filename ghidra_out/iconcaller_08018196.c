// FUN_08018196 @ 08018196

void FUN_08018196(uint param_1)

{
  undefined4 uVar1;
  uint uVar2;
  
  uVar2 = param_1 & 0xffff;
  if (99 < uVar2) {
    uVar2 = 99;
  }
  uVar2 = uVar2 & 0xff;
  if (param_1 == 0) {
    uVar1 = 3;
  }
  else {
    uVar1 = 0;
  }
  FUN_0801f290(0x37,0x40,uVar2 * 2 + 0x124,uVar1);
  if (param_1 == 0) {
    uVar1 = 3;
  }
  else {
    uVar1 = 0;
  }
  FUN_0801f290(0x30,100,uVar2 * 2 + 0x125,uVar1);
  FUN_0801f290(0xab,0x8a,0x139,0);
  if (uVar2 == 7) {
    uVar1 = 0;
  }
  else {
    uVar1 = 3;
  }
  FUN_0801f290(0x6e,0x40,0x138,uVar1);
  return;
}


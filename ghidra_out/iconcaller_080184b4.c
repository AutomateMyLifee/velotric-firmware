// FUN_080184b4 @ 080184b4

void FUN_080184b4(uint param_1)

{
  undefined4 uVar1;
  
  FUN_0801f290(0xcf,8,0xe5,3);
  FUN_0801f290(0xcf,8,0x161,3);
  if ((param_1 & 1) == 0) {
    uVar1 = 3;
  }
  else {
    uVar1 = 0;
  }
  FUN_0801f290(0xcf,8,0x161,uVar1);
  return;
}


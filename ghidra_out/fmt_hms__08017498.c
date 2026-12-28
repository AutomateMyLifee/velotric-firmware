// FUN_08017498 @ 08017498

void FUN_08017498(uint param_1)

{
  undefined1 uVar1;
  uint uVar2;
  uint uVar3;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  
  local_30 = 0;
  local_2c = 0;
  local_28 = 0;
  if (DAT_0801758c < param_1) {
    param_1 = DAT_0801758c;
  }
  uVar2 = ((param_1 / 0xe10) % 10000) % 10000;
  uVar3 = ((param_1 / 0x3c) % 0x3c) % 100;
  if (uVar2 < 100) {
    FUN_080296d4(&local_30,s__02d__02d__02d_08017590,uVar2,uVar3,param_1 % 0x3c);
  }
  else {
    FUN_080296d4(&local_30,s__03d__02d__02d_080175a0,uVar2,uVar3,param_1 % 0x3c);
  }
  uVar1 = FUN_0800023a(&local_30);
  uVar2 = FUN_080105f8(&local_30,uVar1);
  if (*DAT_080175b0 != uVar2) {
    *DAT_080175b0 = (ushort)uVar2;
    FUN_0801f248(0xa9,0x3c,0x91,0x19,0);
  }
  uVar1 = FUN_0800023a(&local_30);
  FUN_0801f3a4(0xa9,0x3c,0x91,&local_30,uVar1,1);
  return;
}


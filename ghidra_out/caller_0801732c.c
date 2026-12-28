// FUN_0801732c @ 0801732c

void FUN_0801732c(uint param_1)

{
  undefined1 uVar1;
  uint uVar2;
  uint uVar3;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  uint local_28;
  
  local_34 = 0;
  local_30 = 0;
  local_2c = 0;
  if (DAT_0801742c < param_1) {
    param_1 = DAT_0801742c;
  }
  uVar3 = (param_1 / 0x3c) % 0x3c;
  uVar2 = param_1 / 0xe10;
  local_28 = param_1 % 0x3c;
  if (uVar2 < 100) {
    FUN_080296d4(&local_34,s__02d__02d_08017430,uVar2,uVar3);
  }
  else if (uVar2 < 1000) {
    FUN_080296d4(&local_34,s__03d__02d_0801743c,uVar2,uVar3);
  }
  else if (uVar2 < 10000) {
    FUN_080296d4(&local_34,s__04d__02d_08017448,uVar2,uVar3);
  }
  else if (uVar2 < DAT_08017454) {
    FUN_080296d4(&local_34,s__05d__02d_08017458,uVar2,uVar3);
  }
  else {
    FUN_080296d4(&local_34,s__06d__02d_08017464,uVar2,uVar3);
  }
  uVar1 = FUN_0800023a(&local_34);
  uVar2 = FUN_080105f8(&local_34,uVar1);
  if (*DAT_08017470 != uVar2) {
    *DAT_08017470 = (ushort)uVar2;
    FUN_0801f248(0xa4,0x79,0x9a,0x1a,0);
  }
  uVar1 = FUN_0800023a(&local_34);
  FUN_0801f3a4(0xa4,0x79,0x7f,&local_34,uVar1,1);
  return;
}


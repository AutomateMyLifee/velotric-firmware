// FUN_08014944 @ 08014944

void FUN_08014944(char param_1)

{
  undefined4 uVar1;
  
  if (param_1 == '\x01') {
    uVar1 = 3;
  }
  else {
    uVar1 = 0;
  }
  FUN_0801f290(0x14,0x29,0x22a,uVar1);
  if (param_1 == '\x05') {
    uVar1 = 3;
  }
  else {
    uVar1 = 0;
  }
  FUN_0801f290(0x122,0x29,0x22b,uVar1);
  return;
}


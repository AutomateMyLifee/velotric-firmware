// FUN_08011ac0 @ 08011ac0

void FUN_08011ac0(uint param_1)

{
  undefined4 uVar1;
  uint uVar2;
  
  if (6000 < param_1) {
    param_1 = 6000;
  }
  uVar2 = param_1 / 0x3c & 0xff;
  FUN_0801fb04(0x4a,0x6c,s_Est__ChargingTime_08011bac,0xffff,0,DAT_08011ba8);
  FUN_0801f290(0x86,0x8a,0x4a,0);
  FUN_0801f290(0xb7,0x8a,0x4b,0);
  if (uVar2 < 10) {
    uVar1 = 3;
  }
  else {
    uVar1 = 0;
  }
  FUN_0801f290(100,0x8a,(uVar2 % 100) / 10 + 0x40,uVar1);
  FUN_0801f290(0x75,0x8a,uVar2 % 10 + 0x40,0);
  FUN_0801f290(0x95,0x8a,((param_1 % 0x3c) % 100) / 10 + 0x40,0);
  FUN_0801f290(0xa6,0x8a,(param_1 % 0x3c) % 10 + 0x40,0);
  return;
}


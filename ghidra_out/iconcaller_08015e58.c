// FUN_08015e58 @ 08015e58

void FUN_08015e58(char param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  
  if (param_1 == '\0') {
    if (*DAT_08015ed4 == '\0') {
      uVar1 = 3;
    }
    else {
      uVar1 = 0;
    }
    FUN_0801f290(0x72,0x27,0x15f,uVar1,param_3,param_4);
    FUN_0801fb04(0x42,0x84,s_This_card_not_bound_08015edc,0,0,DAT_08015ed8);
  }
  else if (param_1 == '\x01') {
    FUN_0801f290(0x72,0x27,0x15f,0,param_3,param_4);
    FUN_0801fb04(0x42,0x84,s_This_card_not_bound_08015edc,0xf9c8,0,DAT_08015ed8);
  }
  return;
}


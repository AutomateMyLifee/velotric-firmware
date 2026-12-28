// FUN_08012fac @ 08012fac

void FUN_08012fac(uint param_1)

{
  undefined4 uVar1;
  uint uVar2;
  uint uVar3;
  undefined2 local_4c [4];
  undefined2 local_44 [4];
  undefined2 local_3c;
  undefined2 local_3a;
  byte abStack_36 [6];
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 uStack_28;
  
  uVar2 = (param_1 << 0x10) >> 0x18;
  local_2c = *DAT_08013160;
  uStack_28 = DAT_08013160[1];
  local_30 = 5;
  FUN_080001a8(local_4c,DAT_08013160 + 2,0x1c);
  param_1 = param_1 & 0xff;
  if (param_1 == 0) {
    FUN_0801f290(0x41,0x19,0xe3,3);
    FUN_0801fb04(0x72,10,s_NFC_CARD_08013168,0xffff,0,DAT_08013164);
    if (uVar2 == 0) {
      uVar1 = 0xfe20;
    }
    else {
      uVar1 = 0;
    }
    FUN_0801f248(local_4c[0],local_44[0],local_3c,local_3a,uVar1);
    if (uVar2 == 0) {
      uVar1 = 0xfe20;
    }
    else {
      uVar1 = 0;
    }
    FUN_0801fb04(0x1d,0x2c,s_NFC_CARD_08013168,0xffff,uVar1,DAT_08013174);
    for (uVar3 = 1; uVar3 < 4; uVar3 = uVar3 + 1 & 0xff) {
      if (abStack_36[uVar3] == uVar2) {
        uVar1 = 0x3a08;
      }
      else {
        uVar1 = 0;
      }
      FUN_0801f248(local_4c[uVar3],local_44[uVar3],local_3c,local_3a,uVar1);
    }
    if (uVar2 == 1) {
      uVar1 = 0x3a08;
    }
    else {
      uVar1 = 0;
    }
    FUN_0801fb04(0x1d,0x45,s_CARD1_08013178,0xffff,uVar1,DAT_08013174);
    if (uVar2 == 2) {
      uVar1 = 0x3a08;
    }
    else {
      uVar1 = 0;
    }
    FUN_0801fb04(0x1d,0x5e,s_CARD2_08013180,0xffff,uVar1,DAT_08013174);
    if (uVar2 == 3) {
      uVar1 = 0x3a08;
    }
    else {
      uVar1 = 0;
    }
    FUN_0801fb04(0x1d,0x77,s_CARD3_08013188,0xffff,uVar1,DAT_08013174);
  }
  else if (param_1 == 1) {
    FUN_0801fb04(0x72,10,s_NFC_CARD_08013168,0xffff,0,DAT_08013164);
  }
  else if (param_1 == 2) {
    FUN_0801f290(0x41,0x19,0xe3,0);
    if (*(char *)(DAT_08013190 + 0xbac) == '\0') {
      uVar1 = 0x106;
    }
    else {
      uVar1 = 0x105;
    }
    FUN_0801f290(0x50,0x6e,uVar1,0);
    if (*(char *)(DAT_08013190 + 0xbac) == '\0') {
      uVar1 = 0x107;
    }
    else {
      uVar1 = 0x108;
    }
    FUN_0801f290(0xaa,0x6e,uVar1,0);
  }
  return;
}


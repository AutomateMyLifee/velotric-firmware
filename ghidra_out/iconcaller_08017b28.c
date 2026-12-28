// FUN_08017b28 @ 08017b28

void FUN_08017b28(int param_1,int param_2,int param_3)

{
  short sVar1;
  short sVar2;
  short sVar3;
  uint uVar4;
  short local_a4 [16];
  short asStack_84 [5];
  short local_7a;
  short local_70;
  short local_6e;
  short local_66;
  short local_64;
  short local_5c;
  short local_5a;
  short local_58;
  short local_56;
  short local_52;
  short local_50;
  short local_4e;
  short local_4c;
  short local_4a;
  short local_48;
  short local_46;
  short local_44;
  short local_42;
  short local_40;
  short local_3e;
  short local_3c;
  short local_3a;
  short local_38;
  short local_36;
  short local_34;
  short local_32;
  short local_30;
  short local_2e;
  short local_2c;
  short local_2a;
  short local_28;
  short local_26;
  short local_24;
  short local_22;
  short local_20;
  short local_1e;
  short local_1c;
  short local_1a;
  short local_18;
  
  FUN_080001a8(asStack_84,DAT_08017e20,0x70);
  sVar1 = (short)param_2;
  local_70 = sVar1 + 1;
  local_6e = sVar1 + 3;
  local_66 = sVar1 + 2;
  local_64 = sVar1 + 4;
  local_5c = sVar1 + 2;
  local_5a = sVar1 + 5;
  local_58 = sVar1 + 6;
  local_56 = sVar1 + 8;
  local_52 = sVar1 + 2;
  local_50 = sVar1 + 5;
  local_4e = sVar1 + 7;
  local_4c = sVar1 + 9;
  local_4a = sVar1 + 0xb;
  local_48 = sVar1 + 2;
  local_46 = sVar1 + 5;
  local_44 = sVar1 + 7;
  local_42 = sVar1 + 10;
  local_40 = sVar1 + 0xc;
  local_3e = sVar1 + 2;
  local_3c = sVar1 + 5;
  local_3a = sVar1 + 7;
  local_38 = sVar1 + 10;
  local_36 = sVar1 + 0xd;
  local_34 = sVar1 + 2;
  local_32 = sVar1 + 5;
  local_30 = sVar1 + 7;
  local_2e = sVar1 + 10;
  local_2c = sVar1 + 0xe;
  local_2a = sVar1 + 2;
  local_28 = sVar1 + 5;
  local_26 = sVar1 + 7;
  local_24 = sVar1 + 10;
  local_22 = sVar1 + 0xf;
  local_20 = sVar1 + 2;
  local_1e = sVar1 + 5;
  local_1c = sVar1 + 7;
  local_1a = sVar1 + 10;
  local_18 = sVar1 + 0x10;
  local_7a = sVar1;
  FUN_080001a8(local_a4,DAT_08017e20 + 0x70,0x14);
  if (*(ushort *)(DAT_08017e24 + 0x40) < 0xb) {
    if (param_3 < param_1) {
      param_1 = param_3;
    }
    FUN_0801f290(0x15,100,asStack_84[param_1 * 5],0);
    FUN_0801f290(0x1f,0x40,asStack_84[param_1 * 5 + 1],0);
    FUN_0801f290(0x28,0x38,asStack_84[param_1 * 5 + 2],0);
    FUN_0801f290(0x2f,0x27,asStack_84[param_1 * 5 + 3],0);
    FUN_0801f290(0x4b,0x27,asStack_84[param_1 * 5 + 4],0);
  }
  else if (param_2 != 0) {
    if (param_3 < param_1) {
      param_1 = param_3;
    }
    sVar3 = sVar1 + -1;
    if (param_1 == 0) {
      FUN_08017adc();
    }
    else {
      sVar2 = (short)param_1;
      if (param_1 < 0xb) {
        local_a4[10] = sVar3 + sVar2;
      }
      else {
        local_a4[10] = sVar1 + 10;
      }
      if (param_1 < 10) {
        local_a4[0xb] = 0x173;
      }
      else if (param_1 < 0x12) {
        local_a4[0xb] = sVar3 + sVar2 + 2;
      }
      else {
        local_a4[0xb] = sVar1 + 0x13;
      }
      if (param_1 < 0x11) {
        local_a4[0xc] = 0x174;
      }
      else if (param_1 == 0x11) {
        local_a4[0xc] = sVar1 + 0x14;
      }
      else if (param_1 == 0x12) {
        local_a4[0xc] = sVar1 + 0x15;
      }
      else if (param_1 < 0x16) {
        local_a4[0xc] = sVar3 + sVar2 + 4;
      }
      else {
        local_a4[0xc] = sVar1 + 0x18;
      }
      if (param_1 < 0x13) {
        local_a4[0xd] = 0x175;
      }
      else if (param_1 < 0x18) {
        local_a4[0xd] = sVar3 + sVar2 + 7;
      }
      else {
        local_a4[0xd] = sVar1 + 0x1e;
      }
      if (param_1 < 0x18) {
        local_a4[0xe] = 0x176;
      }
      else if (param_1 == 0x18) {
        local_a4[0xe] = sVar1 + 0x20;
      }
      else {
        local_a4[0xe] = sVar3 + sVar2 + 9;
      }
      for (uVar4 = 0; uVar4 < 5; uVar4 = uVar4 + 1 & 0xff) {
        FUN_0801f290(local_a4[uVar4 * 2],local_a4[uVar4 * 2 + 1],local_a4[uVar4 + 10],0);
      }
    }
  }
  return;
}


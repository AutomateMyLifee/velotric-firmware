// FUN_08013c08 @ 08013c08

void FUN_08013c08(char param_1)

{
  undefined1 uVar1;
  uint uVar2;
  uint uVar3;
  undefined1 auStack_54 [52];
  
  FUN_080001f8(auStack_54,0x34);
  uVar2 = (uint)*(byte *)(DAT_08013d70 + 0xc6d);
  uVar3 = (uint)*(byte *)(DAT_08013d70 + 0xc6f);
  if (*DAT_08013d78 != param_1) {
    *DAT_08013d78 = param_1;
    FUN_0801f248(0,0x2b,0x140,0x60,0);
  }
  if (param_1 == '\0') {
    FUN_0801f290(0x94,0x2c,0x154,0);
    FUN_0801fb04(0x34,0x5b,s_Searching_for_available_08013d9c,0xffff,0,DAT_08013d7c);
    FUN_0801fb04(0x41,0x73,s_Bluetooth_devices____08013db4,0xffff,0,DAT_08013d7c);
  }
  else if (param_1 == '\x01') {
    FUN_0801f290(0x8e,0x30,0x153,0);
    FUN_0801fb04(0x1c,0x5b,s_No_heart_rate_devices_found_08013d80,0xffff,0,DAT_08013d7c);
  }
  else if (param_1 == '\x02') {
    FUN_08013a44(DAT_08013dcc + uVar2 * 0x14,1,uVar3 == uVar2,0);
    if (1 < *(byte *)(DAT_08013d74 + 0x322)) {
      FUN_08013a44(DAT_08013dcc + (uVar2 + 1) * 0x14,2,uVar3 == uVar2 + 1,0);
    }
    if (2 < *(byte *)(DAT_08013d74 + 0x322)) {
      FUN_08013a44(DAT_08013dcc + (uVar2 + 2) * 0x14,3,uVar3 == uVar2 + 2,0);
    }
  }
  else if (param_1 == '\x03') {
    FUN_080296d4(auStack_54,&DAT_08013dd4,DAT_08013dd0);
    if (*(char *)(DAT_08013dd8 + 0x148) == '\x02') {
      uVar1 = 0;
    }
    else {
      uVar1 = *(undefined1 *)(DAT_08013dd8 + 0x1ac);
    }
    FUN_08013a44(auStack_54,1,1,uVar1);
  }
  return;
}


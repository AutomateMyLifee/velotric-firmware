// FUN_08016de0 @ 08016de0

undefined8 FUN_08016de0(byte param_1,undefined4 param_2)

{
  int iVar1;
  uint local_30;
  undefined4 uStack_2c;
  undefined4 local_28;
  undefined4 local_24;
  
  local_28 = 0;
  local_24 = 0;
  if (99 < param_1) {
    param_1 = 99;
  }
  local_30 = 0;
  FUN_0801f248(0x32,0x79,0x3e,0x1a);
  if ((*(char *)(DAT_08016e8c + 0x182) == '\0') ||
     ((*(char *)(DAT_08016e8c + 0x74c) != '\0' && (*(char *)(DAT_08016e8c + 0x5ec) != '\0')))) {
    FUN_0801f290(0x41,0x79,0x123,0);
    FUN_0801f290(0x57,0x82,0xda,0);
    uStack_2c = param_2;
  }
  else {
    FUN_080296d4(&local_28,&LAB_08016e90,param_1);
    local_30 = FUN_0800023a(&local_28);
    local_30 = local_30 & 0xff;
    uStack_2c = 1;
    iVar1 = FUN_0801f3a4(0x32,0x79,0x1e,&local_28);
    if (iVar1 != 0xffff) {
      FUN_0801f290(iVar1 + 2U & 0xffff,0x81,0xda,0);
    }
  }
  return CONCAT44(uStack_2c,local_30);
}


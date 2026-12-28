// FUN_08013400 @ 08013400

void FUN_08013400(char param_1)

{
  char cVar1;
  undefined4 uVar2;
  
  cVar1 = *(char *)(DAT_080134d0 + 0xb90);
  if (cVar1 == '\0') {
    if (*DAT_080134d4 != '\0') {
      *DAT_080134d4 = '\0';
      FUN_0801f290(0x14,0x14,0x26d,1);
      FUN_0801a3bc(0x66);
      FUN_0801a3bc(0x52);
      FUN_0801a3bc(100);
    }
    if (param_1 == '\0') {
      FUN_0801f290(0x4f,0x48,0x2d,3);
      FUN_0801f290(0x4f,0x48,0x24f,0);
    }
    else if (param_1 == '\x01') {
      FUN_0801f290(0x4f,0x48,0x24f,3);
      FUN_0801f290(0x4f,0x48,0x2d,0);
    }
  }
  else {
    FUN_0801f290(0x14,0x14,0x26d,0);
    if (cVar1 == '\x02') {
      uVar2 = 0x108;
    }
    else {
      uVar2 = 0x107;
    }
    FUN_0801f290(0xaa,0x75,uVar2,0);
    if (cVar1 == '\x01') {
      uVar2 = 0x106;
    }
    else {
      uVar2 = 0x105;
    }
    FUN_0801f290(0x50,0x75,uVar2,0);
    *DAT_080134d4 = '\x01';
  }
  return;
}


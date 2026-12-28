
void FUN_0801fb64(int param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  undefined1 auStack_100 [25];
  undefined1 local_e7;
  undefined1 auStack_e0 [20];
  undefined1 auStack_cc [20];
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined1 auStack_a0 [20];
  undefined1 auStack_8c [25];
  undefined1 local_73;
  undefined1 local_72;
  undefined1 local_71;
  undefined1 auStack_50 [25];
  undefined1 local_37;
  undefined1 local_36;
  undefined1 local_35;
  undefined1 local_24;
  undefined1 local_23;
  undefined1 local_22;
  undefined1 local_1a;
  
  FUN_080001f8(auStack_50,0x38);
  FUN_080001f8(auStack_8c,0x3c);
  FUN_080001f8(auStack_a0,0x14);
  local_ac = 0;
  local_a8 = 0;
  local_a4 = 0;
  local_b8 = 0;
  local_b4 = 0;
  local_b0 = 0;
  FUN_080001f8(auStack_cc,0x14);
  FUN_080001f8(auStack_e0,0x14);
  FUN_080001a8(auStack_100,DAT_0801fd0c,0x20);
  FUN_080001f8(auStack_cc,0x14);
  FUN_080001f8(auStack_8c,0x3c);
  FUN_080001f8(auStack_a0,0x14);
  local_b8 = 0;
  local_b4 = 0;
  local_b0 = 0;
  FUN_080001f8(auStack_50,0x38);
  if (*DAT_0801fd10 == 0) {
    FUN_0800020e(auStack_e0,DAT_0801fd14,0x14);
    FUN_0800020e(auStack_cc,DAT_0801fd14,0x14);
    FUN_0800020e(auStack_8c,DAT_0801fd18,0x1a);
    local_73 = 0x23;
    local_72 = 0x23;
    local_71 = 0;
    FUN_080276d2(auStack_8c,auStack_cc);
    FUN_0802a7e8(auStack_8c,0x2c,8,0x18,auStack_a0);
    FUN_080276d2(auStack_100,auStack_a0);
    local_e7 = 0x40;
    FUN_0802a7e8(auStack_100,0x1a,2,10,&local_ac);
    FUN_080276d2(auStack_50,DAT_0801fd18);
    local_37 = 0x23;
    local_36 = 0x23;
    local_35 = 0;
    FUN_080276d2(auStack_50,auStack_cc);
    local_24 = 0x23;
    local_23 = 0x23;
    local_22 = 0;
    FUN_080276d2(auStack_50,&local_ac);
    local_1a = 0;
    iVar2 = FUN_08022b56(0x37,auStack_50,1,0);
    piVar1 = DAT_0801fd10;
    *DAT_0801fd10 = iVar2;
    if (*piVar1 == 0) {
      return;
    }
  }
  for (uVar3 = 0; (int)uVar3 < *(int *)(*DAT_0801fd10 + 4); uVar3 = uVar3 + 1 & 0xff) {
    for (uVar4 = 0; (int)uVar4 < *(int *)(*DAT_0801fd10 + 4); uVar4 = uVar4 + 1 & 0xff) {
      if ((*(byte *)(*(int *)(*DAT_0801fd10 + 8) + uVar3 * *(int *)(*DAT_0801fd10 + 4) + uVar4) & 1)
          == 0) {
        FUN_0801f54c(uVar4 * 2 + param_1 & 0xffff,uVar3 * 2 + param_2 & 0xffff,2,0xffff);
      }
      else {
        FUN_0801f54c(uVar4 * 2 + param_1 & 0xffff,uVar3 * 2 + param_2 & 0xffff,2,0);
      }
    }
  }
  return;
}


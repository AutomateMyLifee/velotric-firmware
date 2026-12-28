// FUN_08017e28 @ 08017e28

void FUN_08017e28(uint param_1)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 uStack_24;
  
  uVar2 = (param_1 << 8) >> 0x18;
  param_1 = param_1 & 0xffff;
  local_28 = *DAT_08017edc;
  uStack_24 = DAT_08017edc[1];
  local_2c = 0;
  if (999 < param_1) {
    param_1 = 999;
  }
  if (param_1 < *(byte *)(DAT_08017ed8 + uVar2 * 2 + 1)) {
    iVar1 = 0;
  }
  else if (*(byte *)(DAT_08017ed8 + uVar2 * 2) < param_1) {
    iVar1 = 2;
  }
  else {
    iVar1 = 1;
  }
  FUN_0801f290(0xfc,0x38,*(undefined2 *)(DAT_08017ee0 + iVar1 * 4),0);
  FUN_0801f290(299,0x3f,*(undefined2 *)(DAT_08017ee0 + iVar1 * 4 + 2),0);
  if (param_1 < 10) {
    uVar3 = 0x11d;
  }
  else if (param_1 < 100) {
    uVar3 = 0x110;
  }
  else {
    uVar3 = 0x103;
  }
  FUN_080296d4(&local_2c,&DAT_08017ee4,param_1);
  FUN_0801fb04(uVar3,0x3c,&local_2c,0xffff,*(undefined2 *)((int)&local_28 + iVar1 * 2),DAT_08017ee8)
  ;
  return;
}


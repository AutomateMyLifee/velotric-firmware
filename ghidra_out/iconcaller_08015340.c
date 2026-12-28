// FUN_08015340 @ 08015340

void FUN_08015340(uint param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  undefined4 uVar10;
  
  cVar1 = *(char *)(DAT_08015630 + 0xc64);
  uVar6 = (param_1 << 8) >> 0x18;
  uVar7 = (param_1 << 0x10) >> 0x18;
  param_1 = param_1 & 0xff;
  uVar8 = 0;
  uVar9 = 0;
  if (param_1 == 1) {
    uVar8 = 0x14;
    uVar9 = 0xc;
  }
  else if (param_1 == 2) {
    uVar8 = 0x14;
    uVar9 = 0xc;
  }
  else if (param_1 == 3) {
    uVar8 = 0x1c;
    uVar9 = 0xc;
  }
  else if (param_1 == 5) {
    uVar8 = 0x1c;
    uVar9 = 0xc;
  }
  if (param_1 == 1) {
LAB_080153ce:
    if (cVar1 == '\x01') {
      uVar5 = 0xfe20;
    }
    else {
      uVar5 = 0;
    }
    FUN_0801fb04(0xf1,0x53,&LAB_08015638,0xffff,uVar5,DAT_08015634);
    uVar10 = 0;
    uVar5 = DAT_08015634;
    FUN_0801fb04(0xf1,0x71,&LAB_08015638,0x39e8,0,DAT_08015634);
    if (cVar1 == '\x01') {
      iVar2 = 0xf;
    }
    else {
      iVar2 = 4;
    }
    iVar3 = (uVar6 % 100) / 10 + iVar2;
    FUN_0801f290(0xba,0x54,iVar3,0,uVar10,uVar5,iVar3);
    iVar2 = uVar6 % 10 + iVar2;
    FUN_0801f290(0xca,0x54,iVar2,0,uVar10,uVar5,iVar2);
    FUN_0801f248(0xc0,0x7a,6,3,0x39e8);
    uVar10 = 0x39e8;
    FUN_0801f248(0xca,0x7a,6,3,0x39e8);
    if (cVar1 == '\x01') {
      if (uVar9 < uVar6) {
        uVar4 = 0;
      }
      else {
        uVar4 = 6;
      }
      FUN_0801f290(0xaa,0x56,1,uVar4,uVar10,uVar5,iVar2);
      if (uVar6 < uVar8) {
        uVar4 = 0;
      }
      else {
        uVar4 = 6;
      }
      FUN_0801f290(0xdf,0x56,2,uVar4,uVar10,uVar5,iVar2);
    }
    else if (cVar1 == '\x02') {
      if (uVar9 < uVar7) {
        uVar4 = 0;
      }
      else {
        uVar4 = 6;
      }
      FUN_0801f290(0xaa,0x74,1,uVar4,uVar10,uVar5,iVar2);
      if (uVar7 < uVar8) {
        uVar4 = 0;
      }
      else {
        uVar4 = 6;
      }
      FUN_0801f290(0xdf,0x74,2,uVar4,uVar10,uVar5,iVar2);
    }
  }
  else {
    if (param_1 != 2) {
      if (param_1 == 3) goto LAB_080153ce;
      if (param_1 != 5) {
        return;
      }
    }
    if (cVar1 == '\x01') {
      uVar5 = 0xfe20;
    }
    else {
      uVar5 = 0;
    }
    FUN_0801fb04(0xf1,0x53,&LAB_08015638,0xffff,uVar5,DAT_08015634);
    if (cVar1 == '\x02') {
      uVar5 = 0xfe20;
    }
    else {
      uVar5 = 0;
    }
    uVar10 = DAT_08015634;
    FUN_0801fb04(0xf1,0x71,&LAB_08015638,0xffff,uVar5,DAT_08015634);
    if (cVar1 == '\x01') {
      iVar2 = 0xf;
    }
    else {
      iVar2 = 4;
    }
    iVar3 = (uVar6 % 100) / 10 + iVar2;
    FUN_0801f290(0xba,0x54,iVar3,0,uVar5,uVar10,iVar3);
    iVar2 = uVar6 % 10 + iVar2;
    FUN_0801f290(0xca,0x54,iVar2,0,uVar5,uVar10,iVar2);
    if (cVar1 == '\x02') {
      iVar2 = 0xf;
    }
    else {
      iVar2 = 4;
    }
    iVar3 = (uVar7 % 100) / 10 + iVar2;
    FUN_0801f290(0xba,0x72,iVar3,0,uVar5,uVar10,iVar3);
    iVar2 = uVar7 % 10 + iVar2;
    FUN_0801f290(0xca,0x72,iVar2,0,uVar5,uVar10,iVar2);
    if (cVar1 == '\x01') {
      if (uVar9 < uVar6) {
        uVar4 = 0;
      }
      else {
        uVar4 = 6;
      }
      FUN_0801f290(0xaa,0x56,1,uVar4,uVar5,uVar10,iVar2);
      if (uVar6 < uVar8) {
        uVar4 = 0;
      }
      else {
        uVar4 = 6;
      }
      FUN_0801f290(0xdf,0x56,2,uVar4,uVar5,uVar10,iVar2);
    }
    else if (cVar1 == '\x02') {
      if (uVar9 < uVar7) {
        uVar4 = 0;
      }
      else {
        uVar4 = 6;
      }
      FUN_0801f290(0xaa,0x74,1,uVar4,uVar5,uVar10,iVar2);
      if (uVar7 < uVar8) {
        uVar4 = 0;
      }
      else {
        uVar4 = 6;
      }
      FUN_0801f290(0xdf,0x74,2,uVar4,uVar5,uVar10,iVar2);
    }
  }
  return;
}


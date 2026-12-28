// FUN_08016004 @ 08016004

void FUN_08016004(uint param_1)

{
  short sVar1;
  short sVar2;
  char cVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  bool bVar7;
  uint local_34;
  undefined4 local_30;
  undefined4 uStack_2c;
  uint local_28;
  
  uVar5 = param_1 & 0xff;
  local_30 = *DAT_0801619c;
  uStack_2c = DAT_0801619c[1];
  local_34 = 0;
  if (100 < uVar5) {
    uVar5 = 100;
  }
  local_28 = uVar5 / 100;
  sVar2 = (short)((uVar5 % 100) / 10);
  FUN_0801f290(5,5,0x1a,0);
  uVar6 = (param_1 * 0xf) / 100 & 0xff;
  if ((param_1 < 0x15) && (param_1 != 0)) {
    if (uVar6 == 0) {
      uVar6 = 1;
    }
    for (uVar4 = 0; uVar4 < uVar6; uVar4 = uVar4 + 1 & 0xff) {
      FUN_0801f290(7,0x17 - uVar4 & 0xffff,0x1c,0);
    }
  }
  else {
    for (uVar4 = 0; uVar4 < uVar6; uVar4 = uVar4 + 1 & 0xff) {
      FUN_0801f290(7,0x17 - uVar4 & 0xffff,0x1b,0);
    }
  }
  FUN_0801f248(0x13,6,0x33,0x14,0);
  sVar1 = (short)(uVar5 % 10);
  if (uVar5 < 10) {
    cVar3 = '\x02';
    local_30 = CONCAT22(0x27,sVar1 + 0x1d);
  }
  else if (uVar5 < 100) {
    local_30 = CONCAT22(sVar1 + 0x1d,sVar2 + 0x1d);
    cVar3 = '\x03';
    uStack_2c = CONCAT22(uStack_2c._2_2_,0x27);
  }
  else {
    local_30 = CONCAT22(sVar2 + 0x1d,(short)local_28 + 0x1d);
    cVar3 = '\x04';
    uStack_2c = CONCAT22(0x27,sVar1 + 0x1d);
  }
  uVar5 = 0;
  while (bVar7 = cVar3 != '\0', cVar3 = cVar3 + -1, bVar7) {
    FUN_0801f290(local_34 + 0x13,6,*(undefined2 *)((int)&local_30 + uVar5 * 2),0);
    local_34 = local_34 + 0xc & 0xff;
    uVar5 = uVar5 + 1 & 0xff;
  }
  return;
}


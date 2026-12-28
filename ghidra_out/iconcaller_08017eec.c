// FUN_08017eec @ 08017eec

void FUN_08017eec(uint param_1)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  undefined2 local_8c [50];
  uint local_28;
  
  uVar3 = (param_1 << 8) >> 0x18;
  param_1 = param_1 & 0xffff;
  uVar4 = (uint)*(byte *)(DAT_080180b4 + uVar3 * 2);
  uVar2 = (uint)*(byte *)(DAT_080180b4 + uVar3 * 2 + 1);
  local_28 = 0;
  uVar3 = 0;
  FUN_080001a8(local_8c,DAT_080180b8,100);
  local_8c[5] = 0x188;
  local_8c[10] = 0x188;
  local_8c[0xb] = 0x189;
  local_8c[0xf] = 0x188;
  local_8c[0x10] = 0x18a;
  local_8c[0x11] = 0x18b;
  local_8c[0x12] = 0x18d;
  local_8c[0x14] = 0x188;
  local_8c[0x15] = 0x18a;
  local_8c[0x16] = 0x18c;
  local_8c[0x17] = 0x18e;
  local_8c[0x18] = 400;
  local_8c[0x19] = 0x188;
  local_8c[0x1a] = 0x18a;
  local_8c[0x1b] = 0x18c;
  local_8c[0x1c] = 399;
  local_8c[0x1d] = 0x191;
  local_8c[0x1e] = 0x188;
  local_8c[0x1f] = 0x18a;
  local_8c[0x20] = 0x18c;
  local_8c[0x21] = 399;
  local_8c[0x22] = 0x192;
  local_8c[0x23] = 0x188;
  local_8c[0x24] = 0x18a;
  local_8c[0x25] = 0x18c;
  local_8c[0x26] = 399;
  local_8c[0x27] = 0x193;
  local_8c[0x28] = 0x188;
  local_8c[0x29] = 0x18a;
  local_8c[0x2a] = 0x18c;
  local_8c[0x2b] = 399;
  local_8c[0x2c] = 0x194;
  local_8c[0x2d] = 0x188;
  local_8c[0x2e] = 0x18a;
  local_8c[0x2f] = 0x18c;
  local_8c[0x30] = 399;
  local_8c[0x31] = 0x195;
  if (param_1 != 0) {
    if (param_1 < uVar2) {
      uVar3 = 1;
    }
    else if (uVar4 < param_1) {
      uVar3 = 9;
    }
    else {
      local_28 = uVar4 - uVar2 & 0xffff;
      if (local_28 == 0) {
        bVar1 = 8;
      }
      else {
        bVar1 = (byte)((int)((param_1 - uVar2) * 6) / (int)local_28);
      }
      uVar3 = bVar1 + 2 & 0xff;
      if (7 < uVar3) {
        uVar3 = 7;
      }
    }
  }
  if (9 < uVar3) {
    uVar3 = 9;
  }
  FUN_0801f290(0x15,100,local_8c[uVar3 * 5],0);
  FUN_0801f290(0x1f,0x40,local_8c[uVar3 * 5 + 1],0);
  FUN_0801f290(0x28,0x38,local_8c[uVar3 * 5 + 2],0);
  FUN_0801f290(0x2f,0x27,local_8c[uVar3 * 5 + 3],0);
  FUN_0801f290(0x4b,0x27,local_8c[uVar3 * 5 + 4],0);
  return;
}


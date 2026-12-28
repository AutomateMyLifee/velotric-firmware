// FUN_0801999c @ 0801999c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0801999c(void)

{
  uint uVar1;
  undefined4 auStack_114 [12];
  undefined1 auStack_e4 [192];
  undefined4 local_24;
  undefined1 auStack_20 [20];
  
  FUN_080001a8(auStack_20,&DAT_08019a74,0x14);
  local_24 = _LAB_08019a88;
  FUN_080001f8(auStack_e4,0xc0);
  FUN_080001a8(auStack_114,_LAB_08019a8c,0x30);
  if (*(byte *)(_LAB_08019a90 + 0xb7d) < 0x14) {
    if ((*(char *)(_LAB_08019a94 + 0x5ec) == '\0') ||
       ((*(char *)(_LAB_08019a90 + 0xb7d) != '\0' && (*(char *)(_LAB_08019a90 + 0xb7d) != '\x03'))))
    {
      FUN_08025254(auStack_20[*(byte *)(_LAB_08019a90 + 0xb7d)]);
    }
    else if (*(char *)(_LAB_08019a94 + 0x1d7) == '\0') {
      *(undefined1 *)(_LAB_08019a94 + 0x1d7) = 1;
      FUN_0801f290(0xf,0x2d,500,0);
      for (uVar1 = 0; uVar1 < 3; uVar1 = uVar1 + 1 & 0xff) {
        FUN_0801fb04(0x12,auStack_20[uVar1 - 4],
                     auStack_114[(uint)*(byte *)(_LAB_08019a90 + 0xb7d) * 3 + uVar1],0xffff,0xf9c8,
                     _LAB_08019a98);
      }
      FUN_08027bd8(2,10000,_LAB_08019a9c,1,1,1);
    }
  }
  return;
}


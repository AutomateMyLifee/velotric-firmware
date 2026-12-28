// FUN_080105f8 @ 080105f8

uint FUN_080105f8(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  uVar3 = 0;
  for (uVar2 = 0; (int)uVar2 < param_2; uVar2 = uVar2 + 1 & 0xffff) {
    iVar1 = FUN_0801f5a0(0,0,*(undefined1 *)(param_1 + uVar2));
    if (iVar1 != 0xffff) {
      uVar3 = uVar3 + iVar1 & 0xffff;
    }
  }
  return uVar3;
}


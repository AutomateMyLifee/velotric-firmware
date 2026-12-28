// FUN_0801f290 @ 0801f290

void FUN_0801f290(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  int iVar1;
  
  if (param_3 < 0x3d1) {
    iVar1 = *(int *)(DAT_0801f394 + param_3 * 4);
    if (*(char *)(DAT_0801f398 + 0x1d0) == '\0') {
      iVar1 = iVar1 + 0x780000;
    }
    switch(param_4) {
    case 0:
      FUN_0801f4d4(param_2,param_1,*(undefined2 *)(DAT_0801f3a0 + param_3 * 2),
                   *(undefined2 *)(DAT_0801f39c + param_3 * 2),iVar1);
      break;
    case 1:
      FUN_0801f248(param_1,param_2,*(undefined2 *)(DAT_0801f39c + param_3 * 2),
                   *(undefined2 *)(DAT_0801f3a0 + param_3 * 2),0);
      break;
    case 2:
      FUN_0801f248(param_1,param_2,*(undefined2 *)(DAT_0801f39c + param_3 * 2),
                   *(undefined2 *)(DAT_0801f3a0 + param_3 * 2),0xffff);
      break;
    case 3:
      FUN_0801f248(param_1,param_2,*(undefined2 *)(DAT_0801f39c + param_3 * 2),
                   *(undefined2 *)(DAT_0801f3a0 + param_3 * 2),0);
      break;
    case 4:
      FUN_0801f248(param_1,param_2,*(undefined2 *)(DAT_0801f39c + param_3 * 2),
                   *(undefined2 *)(DAT_0801f3a0 + param_3 * 2),0x3a08);
      break;
    case 6:
      FUN_0801f248(param_1,param_2,*(undefined2 *)(DAT_0801f39c + param_3 * 2),
                   *(undefined2 *)(DAT_0801f3a0 + param_3 * 2),0xfe20);
      break;
    case 7:
      FUN_0801f248(param_1,param_2,*(undefined2 *)(DAT_0801f3a0 + param_3 * 2),
                   *(undefined2 *)(DAT_0801f39c + param_3 * 2),0xfe20);
    }
  }
  return;
}


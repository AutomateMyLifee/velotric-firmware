
void FUN_08024c48(uint param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  char *pcVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 local_1c;
  int iStack_18;
  
  local_1c = param_2;
  iStack_18 = param_3;
  FUN_0802a9e0(DAT_08024da8,0x8000,param_3,param_4,param_1);
  pcVar1 = DAT_08024dac;
  if (param_3 != 0) {
    *DAT_08024dac = '\0';
    pcVar1[1] = '\0';
    FUN_0802b55c(DAT_08024db0);
    FUN_0802a1ce(DAT_08024db4,0);
    FUN_0802a1ce(DAT_08024db4,1);
    FUN_0802b5ac(DAT_08024db0);
    puVar2 = DAT_08024db8;
    DAT_08024db8[1] = 0;
    *puVar2 = 0x104;
    puVar2[2] = 0;
    puVar2[5] = 0;
    puVar2[3] = 0x200;
    puVar2[6] = 0;
    puVar2[4] = 0;
    FUN_0802b612(DAT_08024db0);
    iVar3 = DAT_08024dbc;
    *(undefined1 *)(DAT_08024dbc + 0x19) = 1;
    *(undefined4 *)(iVar3 + 8) = local_1c;
    *(int *)(iVar3 + 0x10) = param_3;
    FUN_0802a280(DAT_08024db4,0,iVar3);
    iVar3 = DAT_08024dc0;
    *(undefined1 *)(DAT_08024dc0 + 0x19) = 0;
    *(undefined4 **)(iVar3 + 8) = &local_1c;
    *(int *)(iVar3 + 0x10) = param_3;
    FUN_0802a280(DAT_08024db4,1,iVar3);
    FUN_0802b596(DAT_08024db0);
    FUN_0802a9dc(DAT_08024da8,0x8000);
    FUN_08024624(3);
    FUN_08024624((param_1 << 8) >> 0x18);
    FUN_08024624((param_1 << 0x10) >> 0x18);
    FUN_08024624(param_1 & 0xff);
    FUN_0802b5a0(DAT_08024db0);
    FUN_0802b55c(DAT_08024db0);
    FUN_0802b5ac(DAT_08024db0);
    puVar2 = DAT_08024db8;
    DAT_08024db8[1] = 0;
    *puVar2 = 0x104;
    puVar2[2] = 0x800;
    puVar2[5] = 0;
    puVar2[3] = 0x200;
    puVar2[6] = 0;
    puVar2[4] = 0;
    FUN_0802b612(DAT_08024db0);
    FUN_0802a274(DAT_08024db4,0,1);
    FUN_0802a274(DAT_08024db4,1);
    FUN_0802a32a(DAT_08024db4,0,2);
    FUN_0802a32a(DAT_08024db4,1,2);
    FUN_0802b596(DAT_08024db0);
    FUN_0802b5a0(DAT_08024db0);
    FUN_0802b57e(DAT_08024db0,1);
    FUN_0802b57e(DAT_08024db0,0);
    FUN_0802a1f2(DAT_08024db4,0);
    FUN_0802a1f2(DAT_08024db4,1);
    do {
    } while (*DAT_08024dac == '\0');
    FUN_08024c1c(0);
  }
  return;
}


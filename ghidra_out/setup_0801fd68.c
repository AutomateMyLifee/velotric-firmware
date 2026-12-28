
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0801fd68(short param_1,int param_2,int param_3,int param_4)

{
  ushort *puVar1;
  ushort uVar2;
  
  puVar1 = DAT_0801fdc0;
  uVar2 = param_1 + 0x23;
  *DAT_0801fdc0 = uVar2 >> 8;
  *puVar1 = uVar2 & 0xff;
  *puVar1 = (ushort)((uint)uVar2 + param_3 + -1 >> 8);
  *puVar1 = (uVar2 + (short)param_3) - 1 & 0xff;
  puVar1 = DAT_0801fdc0;
  *DAT_0801fdc0 = (ushort)((uint)param_2 >> 8);
  *puVar1 = (ushort)param_2 & 0xff;
  *puVar1 = (ushort)((uint)(param_2 + param_4 + -1) >> 8);
  *puVar1 = ((ushort)param_2 + (short)param_4) - 1 & 0xff;
  _DAT_60000000 = 0x2c;
  return;
}


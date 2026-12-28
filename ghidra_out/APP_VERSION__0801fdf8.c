// FUN_0801fdf8 @ 0801fdf8

void FUN_0801fdf8(void)

{
  uint uVar1;
  undefined1 auStack_34 [40];
  
  uVar1 = *DAT_0801fe68;
  *DAT_0801fe68 = *DAT_0801fe68 + 1;
  FUN_0801fa3c(*(undefined2 *)(DAT_0801fe6c + uVar1 * 2));
  if (5 < *DAT_0801fe68) {
    *DAT_0801fe68 = 0;
  }
  FUN_080296d4(auStack_34,s_APP_VERSION__s_0801fe84,s_SWDP_DT_R01_1_V040_0801fe70);
  FUN_0801fea8(5,auStack_34);
  FUN_080296d4(auStack_34,s_RX___d_0801fe98,*(undefined4 *)(DAT_0801fe94 + 0x154));
  FUN_0801fea8(7,auStack_34);
  FUN_080296d4(auStack_34,s_AGE___d_0801fea0,*(undefined4 *)(DAT_0801fe94 + 0x90));
  FUN_0801fea8(9,auStack_34);
  return;
}


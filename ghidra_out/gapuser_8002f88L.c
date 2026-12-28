
void FUN_08002f88(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  if (param_1 != 0) {
    if (((*(char *)(DAT_0800302c + (*(byte *)(param_1 + 6) - 1) * 0x100 +
                   (uint)*(byte *)(param_1 + 7)) == *(char *)(param_1 + 8)) &&
        (*(char *)(DAT_0800302c + (*(byte *)(param_1 + 9) - 1) * 0x100 +
                  (uint)*(byte *)(param_1 + 10)) == *(char *)(param_1 + 0xb))) &&
       (*(char *)(DAT_0800302c + (*(byte *)(param_1 + 0xc) - 1) * 0x100 +
                 (uint)*(byte *)(param_1 + 0xd)) == *(char *)(param_1 + 0xe))) {
      *(undefined1 *)(DAT_08003030 + 0x16b) = 1;
      *(undefined1 *)(DAT_08003034 + 0x3f0) = 1;
      FUN_08027bd8(0x15,1000,DAT_08003038,*(undefined1 *)(DAT_08003030 + 0x17a),0xffffffff,1);
      FUN_08005c5a(0x11,0);
    }
    else {
      FUN_08005c5a(0x11,1,param_3,param_4,param_3,param_4);
      *(undefined1 *)(DAT_08003034 + 0x3f0) = 0;
      FUN_08027bd8(0x17,1000,DAT_0800303c,0xffffffff,1,1);
    }
    FUN_08027e2c(0x14);
  }
  return;
}


// FUN_0801a89c @ 0801a89c

void FUN_0801a89c(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  undefined4 uVar5;
  
  iVar1 = DAT_0801acd4;
  switch(param_1 & 0xff) {
  case 0x10:
    FUN_0801ee08();
    FUN_0801a3bc(0x52);
    FUN_0801a3bc(0x54);
    FUN_0801a3bc(0x53);
    iVar1 = DAT_0801acd0;
    if (*(char *)(DAT_0801acd0 + 0xc11) != '\0') {
      if (*(char *)(DAT_0801acd4 + 0x1ac) == '\0') {
        FUN_08025254(0x12);
        return;
      }
      *(undefined1 *)(DAT_0801acd0 + 0xc11) = 0;
      *(undefined1 *)(iVar1 + 0xc10) = 1;
      iVar1 = DAT_0801acd4;
      *(undefined1 *)(DAT_0801acd4 + 0x75a) = 1;
      *(undefined1 *)(iVar1 + 0x74f) = 0x6c;
      *(undefined1 *)(iVar1 + 0x750) = 0x5a;
      *(undefined1 *)(iVar1 + 0x751) = 0x7d;
      *(undefined1 *)(iVar1 + 0x752) = 0x6d;
      *(undefined1 *)(iVar1 + 0x753) = 0x95;
      *(undefined1 *)(iVar1 + 0x754) = 0x7f;
      *(undefined1 *)(iVar1 + 0x755) = 0xa3;
      *(undefined1 *)(iVar1 + 0x756) = 0x97;
      *(undefined1 *)(iVar1 + 0x757) = 0xb4;
      *(undefined1 *)(iVar1 + 0x758) = 0xa5;
    }
    if (*(char *)(DAT_0801acd0 + 0xc10) != *(char *)(DAT_0801acd4 + 0x74c)) {
      *(undefined1 *)(DAT_0801acd4 + 0x5eb) = 1;
    }
    *(undefined1 *)(DAT_0801acd4 + 0x74c) = *(undefined1 *)(DAT_0801acd0 + 0xc10);
    iVar1 = DAT_0801acd4;
    *(undefined1 *)(DAT_0801acd4 + 0x5ec) = *(undefined1 *)(DAT_0801acd0 + 0xc10);
    FUN_080079d4(0xa6,0x20,*(undefined1 *)(iVar1 + 0x74c));
    if (*(char *)(DAT_0801acd4 + 0x5ec) == '\0') {
      uVar3 = *(undefined1 *)(DAT_0801acd4 + 0x182);
    }
    else {
      uVar3 = 7;
    }
    FUN_080079d4(0xa2,3,uVar3);
    FUN_0801c40c();
    break;
  default:
    break;
  case 0x14:
    FUN_0801ee08();
    iVar1 = DAT_0801acd4;
    *(undefined1 *)(DAT_0801acd4 + 0x1bb) = 1;
    *(undefined1 *)(iVar1 + 0x1ba) = 1;
    FUN_0800edb0();
    *(undefined1 *)(DAT_0801acd4 + 0x1c0) = 5;
    iVar1 = DAT_0801acd4;
    *(undefined1 *)(DAT_0801acd4 + 0x691) = *(undefined1 *)(DAT_0801acd0 + 0xb8f);
    FUN_080079d4(0xa2,0xf,*(undefined1 *)(iVar1 + 0x691));
    break;
  case 0x17:
    FUN_0801ee08();
    *(undefined1 *)(DAT_0801acd4 + 0x1ae) = 1;
    FUN_08001f78(*(undefined1 *)(DAT_0801acd0 + 0xb86));
    iVar1 = DAT_0801acd0;
    *(undefined2 *)(DAT_0801acd0 + 0xb88) = *(undefined2 *)(DAT_0801acd0 + 0xb86);
    iVar2 = DAT_0801acd4;
    *(undefined1 *)(DAT_0801acd4 + 0x7b1) = *(undefined1 *)(iVar1 + 0xb86);
    if (*(char *)(iVar2 + 0x7b1) == '\x06') {
      uVar4 = 0;
    }
    else {
      uVar4 = *(undefined2 *)(DAT_0801acd0 + 0xb86);
    }
    FUN_080079d4(0xa2,5,uVar4);
    break;
  case 0x19:
    FUN_0801ee08();
    iVar1 = DAT_0801acd4;
    *(undefined1 *)(DAT_0801acd4 + 0x1bb) = 1;
    *(undefined1 *)(iVar1 + 0x1ba) = 1;
    FUN_0800edb0();
    *(undefined1 *)(DAT_0801acd4 + 0x1c0) = 5;
    iVar1 = DAT_0801acd4;
    *(undefined1 *)(DAT_0801acd4 + 0x7b4) = *(undefined1 *)(DAT_0801acd0 + 0xb99);
    FUN_080079d4(0xa6,0x24,*(undefined1 *)(iVar1 + 0x7b4));
    break;
  case 0x1a:
    FUN_0801ee08();
    iVar1 = DAT_0801acd4;
    *(undefined1 *)(DAT_0801acd4 + 0x7b2) = *(undefined1 *)(DAT_0801acd0 + 0xb91);
    iVar2 = DAT_0801acd4;
    *(undefined1 *)(DAT_0801acd4 + 0x1b0) = *(undefined1 *)(iVar1 + 0x7b2);
    *(undefined1 *)(DAT_0801acd8 + 10) = *(undefined1 *)(iVar2 + 0x16a);
    FUN_080079d4(0xa6,3,*(undefined1 *)(DAT_0801acd4 + 0x7b2));
    break;
  case 0x1b:
    FUN_0801ee08();
    iVar1 = DAT_0801acd4;
    *(undefined1 *)(DAT_0801acd4 + 0x1bb) = 1;
    *(undefined1 *)(iVar1 + 0x1ba) = 1;
    FUN_0800edb0();
    *(undefined1 *)(DAT_0801acd4 + 0x1c0) = 5;
    *(undefined1 *)(DAT_0801acd4 + 0x721) = *(undefined1 *)(DAT_0801acd0 + 0xb8a);
    FUN_080273ec();
    FUN_080079d4(0xa6,1,*(undefined1 *)(DAT_0801acd4 + 0x721));
    break;
  case 0x1c:
    FUN_0801ee08();
    iVar1 = DAT_0801acd4;
    *(undefined1 *)(DAT_0801acd4 + 0x1bb) = 1;
    *(undefined1 *)(iVar1 + 0x1ba) = 1;
    FUN_0800edb0();
    *(undefined1 *)(DAT_0801acd4 + 0x1c0) = 5;
    iVar1 = DAT_0801acd4;
    *(undefined1 *)(DAT_0801acd4 + 0x672) = *(undefined1 *)(DAT_0801acd0 + 0xb93);
    FUN_080079d4(0xa2,0xe,*(undefined1 *)(iVar1 + 0x672));
    break;
  case 0x1d:
    FUN_0801ee08();
    iVar1 = DAT_0801acd4;
    *(undefined2 *)(DAT_0801acd4 + 0x15c) = *(undefined2 *)(DAT_0801acd4 + 0x15c);
    *(undefined1 *)(iVar1 + 0x15e) = *(undefined1 *)(iVar1 + 0x15e);
    *(undefined1 *)(iVar1 + 0x15f) = *(undefined1 *)(iVar1 + 0x15f);
    *(undefined1 *)(DAT_0801acd4 + 0x160) = *(undefined1 *)(DAT_0801acd0 + 0xba5);
    iVar1 = DAT_0801acd4;
    *(undefined1 *)(DAT_0801acd4 + 0x161) = *(undefined1 *)(DAT_0801acd0 + 0xba6);
    *(undefined1 *)(iVar1 + 0x162) = 0;
    FUN_0800f900(0xffffffff);
    FUN_08027bd8(0x2a,200,DAT_0801acdc,0xffffffff,5,1);
    if (*(char *)(DAT_0801acd0 + 0xba8) == '\0') {
      *(undefined1 *)(DAT_0801acd0 + 0xba8) = 1;
      FUN_08027bd8(2,1000,DAT_0801ace0,1,1,1);
      return;
    }
    break;
  case 0x1e:
    FUN_0801ee08();
    iVar1 = DAT_0801acd4;
    *(undefined1 *)(DAT_0801acd4 + 0x1bb) = 1;
    *(undefined1 *)(iVar1 + 0x1ba) = 1;
    FUN_0800edb0();
    *(undefined1 *)(DAT_0801acd4 + 0x1c0) = 5;
    iVar1 = DAT_0801acd4;
    *(undefined1 *)(DAT_0801acd4 + 0x68a) = *(undefined1 *)(DAT_0801acd0 + 0xb97);
    FUN_080079d4(0xa2,6,*(undefined1 *)(iVar1 + 0x68a));
    break;
  case 0x1f:
    FUN_0801ee08();
    iVar1 = DAT_0801acd4;
    *(undefined1 *)(DAT_0801acd4 + 0x731) = *(undefined1 *)(DAT_0801acd0 + 0xb98);
    FUN_08010eb4(*(undefined1 *)(iVar1 + 0x17e));
    FUN_080079d4(0xa2,0x11,*(undefined1 *)(DAT_0801acd4 + 0x731));
    break;
  case 0x21:
    if (*(char *)(DAT_0801acd0 + 0xb9e) == '\0') {
      *(undefined1 *)(DAT_0801acd4 + 0x129) = 1;
      *(undefined1 *)(iVar1 + 0x132) = 5;
      if ((int)((uint)*(byte *)(iVar1 + 0xf9) << 0x1d) < 0) {
        uVar5 = 3;
      }
      else {
        uVar5 = 2;
      }
      FUN_080079a0(0xb2,uVar5,1,param_4,param_3);
    }
    else if (*(char *)(DAT_0801acd0 + 0xb9e) == '\x01') {
      if (*(char *)(DAT_0801acd0 + 0xba2) == '\x01') {
        return;
      }
      if (*(char *)(DAT_0801acd0 + 0xb9d) != '\0') {
        if (*(char *)(DAT_0801acd0 + 0xb9d) == '\x01') {
          *(undefined1 *)(DAT_0801acd4 + 299) = 1;
        }
        else {
          *(undefined1 *)(DAT_0801acd4 + 299) = 0;
        }
        if (*(char *)(DAT_0801acd0 + 0xb9d) == '\x02') {
          *(undefined1 *)(DAT_0801acd0 + 0xb9d) = 0;
          FUN_0801a3bc(0x92);
          FUN_0801a3bc(0x91);
          FUN_0801a3bc(0x90);
          return;
        }
        if (*(char *)(DAT_0801acd0 + 0xba2) != '\0') {
          return;
        }
        *(undefined1 *)(DAT_0801acd0 + 0xba2) = 1;
        FUN_0801f248(0,0,0x140,0xaa,0,param_4);
        FUN_0801f290(0x72,0x12,0x15f,0);
        FUN_0801f290(0x15,0x60,0x21a,0);
        FUN_08011654(3);
        return;
      }
      if (*(char *)(DAT_0801ad64 + 0xb9d) != '\x01') {
        FUN_0801a3bc(0x90);
        *(undefined1 *)(DAT_0801ad64 + 0xb9d) = 2;
        return;
      }
    }
    FUN_0801ee08();
  }
  if (param_1 == 0x21) {
    if (10 < *(ushort *)(DAT_0801ad68 + 0x40)) {
      FUN_08027bd8(2,3000,DAT_0801ad6c,1,1,1);
      return;
    }
    *(undefined1 *)(DAT_0801ad64 + 0xba4) = 1;
  }
  else {
    *(undefined1 *)(DAT_0801ad64 + 0xba3) = 1;
  }
  FUN_08027bd8(2,1000,DAT_0801ad6c,1,1,1);
  FUN_08021214(1);
  return;
}


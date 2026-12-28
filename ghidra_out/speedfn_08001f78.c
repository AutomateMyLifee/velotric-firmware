
void FUN_08001f78(uint param_1)

{
  if (((int)param_1 < 6) && (*(byte *)(DAT_08002064 + 4) != param_1)) {
    *(char *)(DAT_08002064 + 4) = (char)param_1;
    switch(param_1) {
    case 0:
      FUN_0802b938(DAT_08002068,0);
      FUN_0802bb4e(DAT_08002068,1);
      FUN_0802bb4e(DAT_08002068,0);
      break;
    case 1:
      FUN_0802b938(DAT_08002068,0,0xf);
      FUN_0802bb4e(DAT_08002068,1);
      break;
    case 2:
      FUN_0802b938(DAT_08002068,0,0x23);
      FUN_0802bb4e(DAT_08002068,1);
      break;
    case 3:
      FUN_0802b938(DAT_08002068,0,0x2d);
      FUN_0802bb4e(DAT_08002068,1);
      break;
    case 4:
      FUN_0802b938(DAT_08002068,0,0x41);
      FUN_0802bb4e(DAT_08002068,1);
      break;
    case 5:
      FUN_0802b938(DAT_08002068,0,0x55);
      FUN_0802bb4e(DAT_08002068,1);
      break;
    default:
      FUN_0802b938(DAT_08002068,0);
      FUN_0802bb4e(DAT_08002068,1);
      FUN_0802bb4e(DAT_08002068,0);
    }
  }
  return;
}


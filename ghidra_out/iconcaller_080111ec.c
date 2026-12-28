// FUN_080111ec @ 080111ec

void FUN_080111ec(undefined1 param_1)

{
  undefined4 uVar1;
  uint uVar2;
  
  uVar2 = *(uint *)(DAT_080113b8 + 600);
  switch(param_1) {
  case 1:
    FUN_0801fb04(0x77,10,s_UPDATING_080113c0,0xffff,0,DAT_080113bc);
    FUN_0801fb04(0x84,0x87,s_Display_080113d0,0xffff,0,DAT_080113cc);
    FUN_0801f290(0x3b,0x2f,0x253,0);
    break;
  case 2:
    FUN_0801fb04(0x77,10,s_UPDATING_080113c0,0xffff,0,DAT_080113bc);
    FUN_0801fb04(0x7a,0x87,s_Controller_080113d8,0xffff,0,DAT_080113cc);
    FUN_0801f290(0x3b,0x2f,0x253,0);
    break;
  case 3:
    FUN_0801fb04(0x77,10,s_UPDATING_080113c0,0xffff,0,DAT_080113bc);
    FUN_0801fb04(0x84,0x87,s_Battery_080113e4,0xffff,0,DAT_080113cc);
    FUN_0801f290(0x3b,0x2f,0x253,0);
    break;
  case 6:
    FUN_0801fb04(0x77,10,s_UPDATING_080113c0,0xffff,0,DAT_080113bc);
    FUN_0801fb04(0x7a,0x87,s_Bluetooth_080113ec,0xffff,0,DAT_080113cc);
    FUN_0801f290(0x3b,0x2f,0x253,0);
    break;
  case 7:
    FUN_0801fb04(0x65,10,s_UI_UPDATING_080113f8,0xffff,0,DAT_080113bc);
    FUN_0801fb04(0x4a,0x76,s_Est_Updating_Time_08011404,0xffff,0,DAT_080113cc);
    FUN_0801fb04(0x86,0x8e,s_minutes__08011418,0xffff,0,DAT_080113cc);
    if (99 < uVar2) {
      uVar2 = 99;
    }
    if ((uVar2 % 100) / 10 == 0) {
      uVar1 = 3;
    }
    else {
      uVar1 = 0;
    }
    FUN_0801f290(0x6a,0x8e,(uVar2 % 100) / 10 + 0x254,uVar1);
    FUN_0801f290(0x77,0x8e,uVar2 % 10 + 0x254,0);
    if ((uVar2 == 99) || (uVar2 == 0)) {
      FUN_0801f290(0x3b,0x2f,0x253,0);
    }
  }
  return;
}


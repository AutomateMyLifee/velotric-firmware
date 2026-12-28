// FUN_08013380 @ 08013380

void FUN_08013380(uint param_1)

{
  if (param_1 < 4) {
    if (param_1 == 1) {
      FUN_0801f290(0x1e,0x47,0x1f6,3);
      FUN_0801f290(0x10f,0x47,0x1f7,0);
    }
    else if (param_1 == 2) {
      FUN_0801f290(0x1e,0x47,0x1f6,0);
      FUN_0801f290(0x10f,0x47,0x1f7,3);
    }
    else if (param_1 == 3) {
      FUN_0801f290(0x1e,0x47,0x1f6,0);
      FUN_0801f290(0x10f,0x47,0x1f7,0);
    }
  }
  return;
}


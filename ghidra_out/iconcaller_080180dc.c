// FUN_080180dc @ 080180dc

void FUN_080180dc(byte param_1)

{
  switch((uint)param_1) {
  case 1:
  case 2:
  case 3:
  case 4:
  case 5:
    FUN_0801f290(0xf2,0x77,param_1 + 0x14c,0);
  }
  return;
}


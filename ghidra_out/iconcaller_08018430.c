// FUN_08018430 @ 08018430

void FUN_08018430(char param_1)

{
  if (param_1 != '\0') {
    if (param_1 == '\x01') {
      FUN_0801f290(8,0x27,0xe6,0);
      FUN_0801f290(0xe5,0x27,0xe7,3);
      return;
    }
    if (param_1 == '\x02') {
      FUN_0801f290(8,0x27,0xe6,3);
      FUN_0801f290(0xe5,0x27,0xe7,0);
      return;
    }
    if (param_1 == '\x03') {
      FUN_0801f290(8,0x27,0xe6,0);
      FUN_0801f290(0xe5,0x27,0xe7,0);
      return;
    }
  }
  FUN_0801f290(8,0x27,0xe6,3);
  FUN_0801f290(0xe5,0x27,0xe7,3);
  return;
}


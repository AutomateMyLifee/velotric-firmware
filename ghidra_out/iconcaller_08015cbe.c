// FUN_08015cbe @ 08015cbe

void FUN_08015cbe(byte param_1)

{
  FUN_0801f290(0xac,0x47,((uint)param_1 % 100) / 10 + 0x162,0);
  FUN_0801f290(199,0x47,(uint)param_1 % 10 + 0x162,0);
  return;
}


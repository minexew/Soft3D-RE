// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0009a270
// Existing name: Random_SetSeed
// Exact native signature: void __stdcall Random_SetSeed(RandomGenerator * random, uint seed)
// Body: 0x0009a270..0x0009a29b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00043e38", "name": "MyGameUnitMgr_ResetRandomSeed"}]
// callees: []
// refs: []


// RandomGenerator::SetSeed stores the supplied 32-bit state directly at offset 0.

void Random_SetSeed(RandomGenerator *random,uint seed)

{
  random->dwSeed = seed;
  return;
}


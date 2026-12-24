// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e7a88
// Existing name: FixedShiftLeft
// Exact native signature: int __stdcall FixedShiftLeft(int * value, uint shift)
// Body: 0x000e7a88..0x000e7acf
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00129824", "name": "CalculateFixedPointDistance"}, {"address": "00127a04", "name": "FixedVec3_Length"}, {"address": "000e64b8", "name": "PhysicUnit_Update"}]
// callees: [{"address": "00010d98", "name": "Fixed_Set"}]
// refs: ["0x00010d98"]


// 32-bit left shift with ARM register-count semantics. The count is masked to eight bits; counts
// 32..255 return zero and 256 wraps to zero count.

int FixedShiftLeft(int *value,uint shift)

{
  int local_1c;
  uint local_18;
  int *local_14;
  
                    // MOV R3,R2,LSL R3: low eight count bits; LSL by 32..255 yields zero.
  local_18 = shift;
  local_14 = value;
  Fixed_Set(&local_1c,*value << (shift & 0xff));
  return local_1c;
}


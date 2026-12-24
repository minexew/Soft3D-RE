// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00129200
// Existing name: FixedVec2_Normalize
// Exact native signature: Vec2 * __stdcall FixedVec2_Normalize(Vec2 * output, Vec2 * input)
// Body: 0x00129200..0x0012929f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "001279d0", "name": "FixedInverseSqrtDuplicate"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "0012968c", "name": "FixedVec2_SquaredLength"}, {"address": "00010d60", "name": "Fixed_Copy"}]
// refs: ["0x00010d60", "0x00011158", "0x001279d0", "0x0012968c"]


// FixedVec2 normalize. inverse=FixedInverseSqrt(x*x+y*y); output components are input*inverse in
// x,y order.

Vec2 * FixedVec2_Normalize(Vec2 *output,Vec2 *input)

{
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  Vec2 *local_18;
  Vec2 *local_14;
  
  local_18 = input;
  local_14 = output;
  local_1c = FixedVec2_SquaredLength(input);
  local_20 = FixedInverseSqrtDuplicate(&local_1c);
  Fixed_Copy(&local_1c,&local_20);
  local_24 = FixedMultiply(&local_18->nX,&local_1c);
  Fixed_Copy(&local_14->nX,&local_24);
  local_28 = FixedMultiply(&local_18->nY,&local_1c);
  Fixed_Copy(&local_14->nY,&local_28);
  return local_14;
}


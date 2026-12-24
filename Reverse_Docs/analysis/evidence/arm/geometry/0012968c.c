// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0012968c
// Existing name: FixedVec2_SquaredLength
// Exact native signature: int __stdcall FixedVec2_SquaredLength(Vec2 * input)
// Body: 0x0012968c..0x001296f3
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00129200", "name": "FixedVec2_Normalize"}]
// callees: [{"address": "000111e4", "name": "FixedAdd"}, {"address": "00011158", "name": "FixedMultiply"}]
// refs: ["0x00011158", "0x000111e4"]


// FixedVec2 squared length. Separate fixed multiplies and one wrapped add.

int FixedVec2_SquaredLength(Vec2 *input)

{
  int iVar1;
  int local_28;
  int local_24 [2];
  Vec2 *local_1c;
  
  local_1c = input;
  local_24[0] = FixedMultiply(&input->nX,&input->nX);
  local_28 = FixedMultiply(&local_1c->nY,&local_1c->nY);
  iVar1 = FixedAdd(local_24,&local_28);
  return iVar1;
}


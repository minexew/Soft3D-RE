// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00061ca0
// Existing name: FixedVec2_Dot
// Exact native signature: int __stdcall FixedVec2_Dot(Vec2 * left, Vec2 * right)
// Body: 0x00061ca0..0x00061d0b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0005af24", "name": "GameUIDlg_RenderMap"}]
// callees: [{"address": "000111e4", "name": "FixedAdd"}, {"address": "00011158", "name": "FixedMultiply"}]
// refs: ["0x00011158", "0x000111e4"]


// FixedVec2 dot. Separate fixed multiplies followed by wrapped add; not a 64-bit accumulator.

int FixedVec2_Dot(Vec2 *left,Vec2 *right)

{
  int iVar1;
  int local_2c;
  int local_28 [2];
  Vec2 *local_20;
  Vec2 *local_1c;
  
  local_20 = right;
  local_1c = left;
  local_28[0] = FixedMultiply(&left->nX,&right->nX);
  local_2c = FixedMultiply(&local_1c->nY,&local_20->nY);
  iVar1 = FixedAdd(local_28,&local_2c);
  return iVar1;
}


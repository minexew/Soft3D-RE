// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00061bf8
// Existing name: FixedVec2_Length
// Exact native signature: int __stdcall FixedVec2_Length(Vec2 * input)
// Body: 0x00061bf8..0x00061c6b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0005af24", "name": "GameUIDlg_RenderMap"}]
// callees: [{"address": "000111e4", "name": "FixedAdd"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "00061c6c", "name": "FixedSqrtFromPointer"}]
// refs: ["0x00011158", "0x000111e4", "0x00061c6c"]


// FixedVec2 length. Separate fixed multiplies and wrapped add form x*x+y*y, then native FixedSqrt.

int FixedVec2_Length(Vec2 *input)

{
  int32_t iVar1;
  int local_2c;
  int local_28;
  int32_t local_24 [2];
  Vec2 *local_1c;
  
  local_1c = input;
  local_28 = FixedMultiply(&input->nX,&input->nX);
  local_2c = FixedMultiply(&local_1c->nY,&local_1c->nY);
  local_24[0] = FixedAdd(&local_28,&local_2c);
  iVar1 = FixedSqrtFromPointer(local_24);
  return iVar1;
}


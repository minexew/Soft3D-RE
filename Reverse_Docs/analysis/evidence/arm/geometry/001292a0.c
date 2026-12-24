// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x001292a0
// Existing name: FixedVec2_TransformMatrix
// Exact native signature: Vec2 * __stdcall FixedVec2_TransformMatrix(Vec2 * output, Vec2 * input, Matrix4 * matrix)
// Body: 0x001292a0..0x001293bf
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000111e4", "name": "FixedAdd"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "00010d60", "name": "Fixed_Copy"}]
// refs: ["0x00010d60", "0x00011158", "0x000111e4"]


// Transform Vec2 by Matrix4. Native parameters output,input,matrix; rows (0,4)+12 and (1,5)+13 use
// separate fixed multiplies/adds.

Vec2 * FixedVec2_TransformMatrix(Vec2 *output,Vec2 *input,Matrix4 *matrix)

{
  int local_48;
  int local_44;
  int local_40;
  undefined4 local_3c;
  int local_38;
  int local_34;
  int local_30;
  undefined4 local_2c;
  int local_28;
  Matrix4 *local_24;
  Vec2 *local_20;
  Vec2 *local_1c;
  
  local_28 = input->nX;
  local_24 = matrix;
  local_20 = input;
  local_1c = output;
  local_34 = FixedMultiply(matrix->aValues,&local_28);
  local_38 = FixedMultiply(local_24->aValues + 4,&local_20->nY);
  local_30 = FixedAdd(&local_34,&local_38);
  local_2c = FixedAdd(&local_30,local_24->aValues + 0xc);
  Fixed_Copy(&local_1c->nX,&local_2c);
  local_44 = FixedMultiply(local_24->aValues + 1,&local_28);
  local_48 = FixedMultiply(local_24->aValues + 5,&local_20->nY);
  local_40 = FixedAdd(&local_44,&local_48);
  local_3c = FixedAdd(&local_40,local_24->aValues + 0xd);
  Fixed_Copy(&local_1c->nY,&local_3c);
  return local_1c;
}


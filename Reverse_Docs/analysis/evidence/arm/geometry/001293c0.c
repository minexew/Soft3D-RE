// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x001293c0
// Existing name: FixedVec2_TransformPerspective
// Exact native signature: Vec2 * __stdcall FixedVec2_TransformPerspective(Vec2 * output, Vec2 * input, Matrix4 * matrix)
// Body: 0x001293c0..0x0012959b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000111e4", "name": "FixedAdd"}, {"address": "0001deac", "name": "FixedDivide"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}]
// refs: ["0x00008000", "0x00010000", "0x00010d60", "0x00010d98", "0x00011158", "0x000111e4", "0x0001deac"]


// Projective Vec2 transform. Computes w from entries 3,7,15 and reciprocal first, then multiplies
// affine x,y by it; zero w follows FixedDivide.

Vec2 * FixedVec2_TransformPerspective(Vec2 *output,Vec2 *input,Matrix4 *matrix)

{
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int iStack_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  Matrix4 *local_24;
  Vec2 *local_20;
  Vec2 *local_1c;
  
  local_24 = matrix;
  local_20 = input;
  local_1c = output;
  local_30 = FixedMultiply(matrix->aValues + 3,&input->nX);
  local_34 = FixedMultiply(local_24->aValues + 7,&local_20->nY);
  local_2c = FixedAdd(&local_30,&local_34);
  local_28 = FixedAdd(&local_2c,local_24->aValues + 0xf);
  Fixed_Set(&iStack_3c,0x10000);
  local_38 = FixedDivide(&iStack_3c,&local_28);
  Fixed_Copy(&local_28,&local_38);
  local_40 = local_20->nX;
  local_50 = FixedMultiply(local_24->aValues,&local_40);
  local_54 = FixedMultiply(local_24->aValues + 4,&local_20->nY);
  local_4c = FixedAdd(&local_50,&local_54);
  local_48 = FixedAdd(&local_4c,local_24->aValues + 0xc);
  local_44 = FixedMultiply(&local_48,&local_28);
  Fixed_Copy(&local_1c->nX,&local_44);
  local_64 = FixedMultiply(local_24->aValues + 1,&local_40);
  local_68 = FixedMultiply(local_24->aValues + 5,&local_20->nY);
  local_60 = FixedAdd(&local_64,&local_68);
  local_5c = FixedAdd(&local_60,local_24->aValues + 0xd);
  local_58 = FixedMultiply(&local_5c,&local_28);
  Fixed_Copy(&local_1c->nY,&local_58);
  return local_1c;
}


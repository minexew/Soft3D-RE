// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00127678
// Existing name: FixedVec4_TransformMatrix
// Exact native signature: Vec4 * __stdcall FixedVec4_TransformMatrix(Vec4 * output, Vec4 * input, Matrix4 * matrix)
// Body: 0x00127678..0x001279cf
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00128f50", "name": "FixedVec3_Project"}]
// callees: [{"address": "000111e4", "name": "FixedAdd"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "00010d60", "name": "Fixed_Copy"}]
// refs: ["0x00010d60", "0x00011158", "0x000111e4"]


// FixedVec4 matrix transform. Native output,input,matrix order; computes rows 0..3 with entries
// row,row+4,row+8,row+12 and separate fixed multiplies/adds.

Vec4 * FixedVec4_TransformMatrix(Vec4 *output,Vec4 *input,Matrix4 *matrix)

{
  int local_a0;
  int local_9c;
  int local_98;
  int local_94;
  int local_90;
  int local_8c;
  undefined4 local_88;
  int local_84;
  int local_80;
  int local_7c;
  int local_78;
  int local_74;
  int local_70;
  undefined4 local_6c;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  undefined4 local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  undefined4 local_34;
  int local_30;
  int local_2c;
  int local_28;
  Matrix4 *local_24;
  Vec4 *local_20;
  Vec4 *local_1c;
  
  local_28 = input->nX;
  local_2c = input->nY;
  local_30 = input->nZ;
  local_24 = matrix;
  local_20 = input;
  local_1c = output;
  local_40 = FixedMultiply(matrix->aValues,&local_28);
  local_44 = FixedMultiply(local_24->aValues + 4,&local_2c);
  local_3c = FixedAdd(&local_40,&local_44);
  local_48 = FixedMultiply(local_24->aValues + 8,&local_30);
  local_38 = FixedAdd(&local_3c,&local_48);
  local_4c = FixedMultiply(local_24->aValues + 0xc,&local_20->nW);
  local_34 = FixedAdd(&local_38,&local_4c);
  Fixed_Copy(&local_1c->nX,&local_34);
  local_5c = FixedMultiply(local_24->aValues + 1,&local_28);
  local_60 = FixedMultiply(local_24->aValues + 5,&local_2c);
  local_58 = FixedAdd(&local_5c,&local_60);
  local_64 = FixedMultiply(local_24->aValues + 9,&local_30);
  local_54 = FixedAdd(&local_58,&local_64);
  local_68 = FixedMultiply(local_24->aValues + 0xd,&local_20->nW);
  local_50 = FixedAdd(&local_54,&local_68);
  Fixed_Copy(&local_1c->nY,&local_50);
  local_78 = FixedMultiply(local_24->aValues + 2,&local_28);
  local_7c = FixedMultiply(local_24->aValues + 6,&local_2c);
  local_74 = FixedAdd(&local_78,&local_7c);
  local_80 = FixedMultiply(local_24->aValues + 10,&local_30);
  local_70 = FixedAdd(&local_74,&local_80);
  local_84 = FixedMultiply(local_24->aValues + 0xe,&local_20->nW);
  local_6c = FixedAdd(&local_70,&local_84);
  Fixed_Copy(&local_1c->nZ,&local_6c);
  local_94 = FixedMultiply(local_24->aValues + 3,&local_28);
  local_98 = FixedMultiply(local_24->aValues + 7,&local_2c);
  local_90 = FixedAdd(&local_94,&local_98);
  local_9c = FixedMultiply(local_24->aValues + 0xb,&local_30);
  local_8c = FixedAdd(&local_90,&local_9c);
  local_a0 = FixedMultiply(local_24->aValues + 0xf,&local_20->nW);
  local_88 = FixedAdd(&local_8c,&local_a0);
  Fixed_Copy(&local_1c->nW,&local_88);
  return local_1c;
}


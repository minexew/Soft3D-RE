// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00130414
// Existing name: FixedVec4_TransformInverseMatrix
// Exact native signature: Vec4 * __stdcall FixedVec4_TransformInverseMatrix(Vec4 * output, Vec4 * input, Matrix4 * matrix)
// Body: 0x00130414..0x0013077f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000111e4", "name": "FixedAdd"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "0011be64", "name": "Matrix4_Invert"}, {"address": "00050ec8", "name": "Matrix4_Zero"}]
// refs: ["0x00010d60", "0x00011158", "0x000111e4", "0x00050ec8", "0x0011be64"]


// Inverse-matrix Vec4 transform. Inverts r2 matrix, then multiplies input Vec4 by CONTIGUOUS
// inverse rows: output x uses entries 0,1,2,3; y uses 4,5,6,7; z 8,9,10,11; w 12,13,14,15. Do not
// reuse strided FixedVec4_TransformMatrix.

Vec4 * FixedVec4_TransformInverseMatrix(Vec4 *output,Vec4 *input,Matrix4 *matrix)

{
  int local_e4;
  int local_e0;
  int local_dc;
  int local_d8;
  int local_d4;
  int local_d0;
  undefined4 local_cc;
  int local_c8;
  int local_c4;
  int local_c0;
  int local_bc;
  int local_b8;
  int local_b4;
  undefined4 local_b0;
  int local_ac;
  int local_a8;
  int local_a4;
  int local_a0;
  int local_9c;
  int local_98;
  undefined4 local_94;
  int local_90;
  int local_8c;
  int local_88;
  int local_84;
  int local_80;
  int local_7c;
  undefined4 local_78;
  int local_74;
  int local_70;
  int local_6c;
  Matrix4 MStack_68;
  Matrix4 *local_24;
  Vec4 *local_20;
  Vec4 *local_1c;
  
  local_24 = matrix;
  local_20 = input;
  local_1c = output;
  Matrix4_Zero(MStack_68.aValues);
  Matrix4_Invert(&MStack_68,local_24);
  local_6c = local_20->nX;
  local_70 = local_20->nY;
  local_74 = local_20->nZ;
  local_84 = FixedMultiply(&local_6c,MStack_68.aValues);
  local_88 = FixedMultiply(&local_70,MStack_68.aValues + 1);
  local_80 = FixedAdd(&local_84,&local_88);
  local_8c = FixedMultiply(&local_74,MStack_68.aValues + 2);
  local_7c = FixedAdd(&local_80,&local_8c);
  local_90 = FixedMultiply(&local_20->nW,MStack_68.aValues + 3);
  local_78 = FixedAdd(&local_7c,&local_90);
  Fixed_Copy(&local_1c->nX,&local_78);
  local_a0 = FixedMultiply(&local_6c,MStack_68.aValues + 4);
  local_a4 = FixedMultiply(&local_70,MStack_68.aValues + 5);
  local_9c = FixedAdd(&local_a0,&local_a4);
  local_a8 = FixedMultiply(&local_74,MStack_68.aValues + 6);
  local_98 = FixedAdd(&local_9c,&local_a8);
  local_ac = FixedMultiply(&local_20->nW,MStack_68.aValues + 7);
  local_94 = FixedAdd(&local_98,&local_ac);
  Fixed_Copy(&local_1c->nY,&local_94);
  local_bc = FixedMultiply(&local_6c,MStack_68.aValues + 8);
  local_c0 = FixedMultiply(&local_70,MStack_68.aValues + 9);
  local_b8 = FixedAdd(&local_bc,&local_c0);
  local_c4 = FixedMultiply(&local_74,MStack_68.aValues + 10);
  local_b4 = FixedAdd(&local_b8,&local_c4);
  local_c8 = FixedMultiply(&local_20->nW,MStack_68.aValues + 0xb);
  local_b0 = FixedAdd(&local_b4,&local_c8);
  Fixed_Copy(&local_1c->nZ,&local_b0);
  local_d8 = FixedMultiply(&local_6c,MStack_68.aValues + 0xc);
  local_dc = FixedMultiply(&local_70,MStack_68.aValues + 0xd);
  local_d4 = FixedAdd(&local_d8,&local_dc);
  local_e0 = FixedMultiply(&local_74,MStack_68.aValues + 0xe);
  local_d0 = FixedAdd(&local_d4,&local_e0);
  local_e4 = FixedMultiply(&local_20->nW,MStack_68.aValues + 0xf);
  local_cc = FixedAdd(&local_d0,&local_e4);
  Fixed_Copy(&local_1c->nW,&local_cc);
  return local_1c;
}


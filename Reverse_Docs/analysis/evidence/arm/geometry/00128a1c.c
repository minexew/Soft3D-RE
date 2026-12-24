// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00128a1c
// Existing name: FixedVec3_TransformPerspective
// Exact native signature: Vec3 * __stdcall FixedVec3_TransformPerspective(Vec3 * output, Vec3 * input, Matrix4 * matrix)
// Body: 0x00128a1c..0x00128d5b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000111e4", "name": "FixedAdd"}, {"address": "0001deac", "name": "FixedDivide"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}]
// refs: ["0x00008000", "0x00010000", "0x00010d60", "0x00010d98", "0x00011158", "0x000111e4", "0x0001deac"]


// Projective Vec3 transform. w uses entries 3,7,11,15; reciprocal computed before affine rows; each
// affine result then multiplies by inverse w.

Vec3 * FixedVec3_TransformPerspective(Vec3 *output,Vec3 *input,Matrix4 *matrix)

{
  int local_a0;
  int local_9c;
  int local_98;
  int local_94;
  int local_90;
  int local_8c;
  int local_88;
  int local_84;
  int local_80;
  int local_7c;
  int local_78;
  int local_74;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int iStack_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  Matrix4 *local_24;
  Vec3 *local_20;
  Vec3 *local_1c;
  
  local_24 = matrix;
  local_20 = input;
  local_1c = output;
  local_34 = FixedMultiply(matrix->aValues + 3,&input->nX);
  local_38 = FixedMultiply(local_24->aValues + 7,&local_20->nY);
  local_30 = FixedAdd(&local_34,&local_38);
  local_3c = FixedMultiply(local_24->aValues + 0xb,&local_20->nZ);
  local_2c = FixedAdd(&local_30,&local_3c);
  local_28 = FixedAdd(&local_2c,local_24->aValues + 0xf);
  Fixed_Set(&iStack_44,0x10000);
  local_40 = FixedDivide(&iStack_44,&local_28);
  Fixed_Copy(&local_28,&local_40);
  local_48 = local_20->nX;
  local_4c = local_20->nY;
  local_60 = FixedMultiply(local_24->aValues,&local_48);
  local_64 = FixedMultiply(local_24->aValues + 4,&local_4c);
  local_5c = FixedAdd(&local_60,&local_64);
  local_68 = FixedMultiply(local_24->aValues + 8,&local_20->nZ);
  local_58 = FixedAdd(&local_5c,&local_68);
  local_54 = FixedAdd(&local_58,local_24->aValues + 0xc);
  local_50 = FixedMultiply(&local_54,&local_28);
  Fixed_Copy(&local_1c->nX,&local_50);
  local_7c = FixedMultiply(local_24->aValues + 1,&local_48);
  local_80 = FixedMultiply(local_24->aValues + 5,&local_4c);
  local_78 = FixedAdd(&local_7c,&local_80);
  local_84 = FixedMultiply(local_24->aValues + 9,&local_20->nZ);
  local_74 = FixedAdd(&local_78,&local_84);
  local_70 = FixedAdd(&local_74,local_24->aValues + 0xd);
  local_6c = FixedMultiply(&local_70,&local_28);
  Fixed_Copy(&local_1c->nY,&local_6c);
  local_98 = FixedMultiply(local_24->aValues + 2,&local_48);
  local_9c = FixedMultiply(local_24->aValues + 6,&local_4c);
  local_94 = FixedAdd(&local_98,&local_9c);
  local_a0 = FixedMultiply(local_24->aValues + 10,&local_20->nZ);
  local_90 = FixedAdd(&local_94,&local_a0);
  local_8c = FixedAdd(&local_90,local_24->aValues + 0xe);
  local_88 = FixedMultiply(&local_8c,&local_28);
  Fixed_Copy(&local_1c->nZ,&local_88);
  return local_1c;
}


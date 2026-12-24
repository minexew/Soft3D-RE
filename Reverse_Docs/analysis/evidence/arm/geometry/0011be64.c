// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0011be64
// Existing name: Matrix4_Invert
// Exact native signature: Matrix4 * __stdcall Matrix4_Invert(Matrix4 * output, Matrix4 * input)
// Body: 0x0011be64..0x0011cc8f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00130414", "name": "FixedVec4_TransformInverseMatrix"}, {"address": "001291c8", "name": "Matrix4_InvertInto"}]
// callees: [{"address": "0001deac", "name": "FixedDivide"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "000116c8", "name": "FixedNegate"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "0011b708", "name": "Matrix3x3_Determinant"}, {"address": "0011b370", "name": "Matrix4_Determinant"}]
// refs: ["0x00008000", "0x00010000", "0x00010d60", "0x00010d98", "0x00011158", "0x000116c8", "0x0001deac", "0x0011b370", "0x0011b708"]


// Full Matrix4 inverse. Computes determinant and all 16 cofactor/inverse-determinant products in
// native fixed operation order; zero determinant follows FixedDivide zero result.

Matrix4 * Matrix4_Invert(Matrix4 *output,Matrix4 *input)

{
  int local_c4;
  int local_c0;
  int local_bc;
  int local_b8;
  int local_b4;
  int local_b0;
  int local_ac;
  int local_a8;
  int local_a4;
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
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int iStack_24;
  int local_20;
  int local_1c;
  Matrix4 *local_18;
  Matrix4 *local_14;
  
  local_18 = input;
  local_14 = output;
  local_1c = Matrix4_Determinant(input);
  Fixed_Set(&iStack_24,0x10000);
  local_20 = FixedDivide(&iStack_24,&local_1c);
  local_2c = Matrix3x3_Determinant
                       (local_18->aValues[5],local_18->aValues[9],local_18->aValues[0xd],
                        local_18->aValues[6],local_18->aValues[10],local_18->aValues[0xe],
                        local_18->aValues[7],local_18->aValues[0xb],local_18->aValues[0xf]);
  local_28 = FixedMultiply(&local_2c,&local_20);
  Fixed_Copy(local_14->aValues,&local_28);
  local_38 = Matrix3x3_Determinant
                       (local_18->aValues[4],local_18->aValues[8],local_18->aValues[0xc],
                        local_18->aValues[6],local_18->aValues[10],local_18->aValues[0xe],
                        local_18->aValues[7],local_18->aValues[0xb],local_18->aValues[0xf]);
  local_34 = FixedNegate(&local_38);
  local_30 = FixedMultiply(&local_34,&local_20);
  Fixed_Copy(local_14->aValues + 4,&local_30);
  local_40 = Matrix3x3_Determinant
                       (local_18->aValues[4],local_18->aValues[8],local_18->aValues[0xc],
                        local_18->aValues[5],local_18->aValues[9],local_18->aValues[0xd],
                        local_18->aValues[7],local_18->aValues[0xb],local_18->aValues[0xf]);
  local_3c = FixedMultiply(&local_40,&local_20);
  Fixed_Copy(local_14->aValues + 8,&local_3c);
  local_4c = Matrix3x3_Determinant
                       (local_18->aValues[4],local_18->aValues[8],local_18->aValues[0xc],
                        local_18->aValues[5],local_18->aValues[9],local_18->aValues[0xd],
                        local_18->aValues[6],local_18->aValues[10],local_18->aValues[0xe]);
  local_48 = FixedNegate(&local_4c);
  local_44 = FixedMultiply(&local_48,&local_20);
  Fixed_Copy(local_14->aValues + 0xc,&local_44);
  local_58 = Matrix3x3_Determinant
                       (local_18->aValues[1],local_18->aValues[9],local_18->aValues[0xd],
                        local_18->aValues[2],local_18->aValues[10],local_18->aValues[0xe],
                        local_18->aValues[3],local_18->aValues[0xb],local_18->aValues[0xf]);
  local_54 = FixedNegate(&local_58);
  local_50 = FixedMultiply(&local_54,&local_20);
  Fixed_Copy(local_14->aValues + 1,&local_50);
  local_60 = Matrix3x3_Determinant
                       (local_18->aValues[0],local_18->aValues[8],local_18->aValues[0xc],
                        local_18->aValues[2],local_18->aValues[10],local_18->aValues[0xe],
                        local_18->aValues[3],local_18->aValues[0xb],local_18->aValues[0xf]);
  local_5c = FixedMultiply(&local_60,&local_20);
  Fixed_Copy(local_14->aValues + 5,&local_5c);
  local_6c = Matrix3x3_Determinant
                       (local_18->aValues[0],local_18->aValues[8],local_18->aValues[0xc],
                        local_18->aValues[1],local_18->aValues[9],local_18->aValues[0xd],
                        local_18->aValues[3],local_18->aValues[0xb],local_18->aValues[0xf]);
  local_68 = FixedNegate(&local_6c);
  local_64 = FixedMultiply(&local_68,&local_20);
  Fixed_Copy(local_14->aValues + 9,&local_64);
  local_74 = Matrix3x3_Determinant
                       (local_18->aValues[0],local_18->aValues[8],local_18->aValues[0xc],
                        local_18->aValues[1],local_18->aValues[9],local_18->aValues[0xd],
                        local_18->aValues[2],local_18->aValues[10],local_18->aValues[0xe]);
  local_70 = FixedMultiply(&local_74,&local_20);
  Fixed_Copy(local_14->aValues + 0xd,&local_70);
  local_7c = Matrix3x3_Determinant
                       (local_18->aValues[1],local_18->aValues[5],local_18->aValues[0xd],
                        local_18->aValues[2],local_18->aValues[6],local_18->aValues[0xe],
                        local_18->aValues[3],local_18->aValues[7],local_18->aValues[0xf]);
  local_78 = FixedMultiply(&local_7c,&local_20);
  Fixed_Copy(local_14->aValues + 2,&local_78);
  local_88 = Matrix3x3_Determinant
                       (local_18->aValues[0],local_18->aValues[4],local_18->aValues[0xc],
                        local_18->aValues[2],local_18->aValues[6],local_18->aValues[0xe],
                        local_18->aValues[3],local_18->aValues[7],local_18->aValues[0xf]);
  local_84 = FixedNegate(&local_88);
  local_80 = FixedMultiply(&local_84,&local_20);
  Fixed_Copy(local_14->aValues + 6,&local_80);
  local_90 = Matrix3x3_Determinant
                       (local_18->aValues[0],local_18->aValues[4],local_18->aValues[0xc],
                        local_18->aValues[1],local_18->aValues[5],local_18->aValues[0xd],
                        local_18->aValues[3],local_18->aValues[7],local_18->aValues[0xf]);
  local_8c = FixedMultiply(&local_90,&local_20);
  Fixed_Copy(local_14->aValues + 10,&local_8c);
  local_9c = Matrix3x3_Determinant
                       (local_18->aValues[0],local_18->aValues[4],local_18->aValues[0xc],
                        local_18->aValues[1],local_18->aValues[5],local_18->aValues[0xd],
                        local_18->aValues[2],local_18->aValues[6],local_18->aValues[0xe]);
  local_98 = FixedNegate(&local_9c);
  local_94 = FixedMultiply(&local_98,&local_20);
  Fixed_Copy(local_14->aValues + 0xe,&local_94);
  local_a8 = Matrix3x3_Determinant
                       (local_18->aValues[1],local_18->aValues[5],local_18->aValues[9],
                        local_18->aValues[2],local_18->aValues[6],local_18->aValues[10],
                        local_18->aValues[3],local_18->aValues[7],local_18->aValues[0xb]);
  local_a4 = FixedNegate(&local_a8);
  local_a0 = FixedMultiply(&local_a4,&local_20);
  Fixed_Copy(local_14->aValues + 3,&local_a0);
  local_b0 = Matrix3x3_Determinant
                       (local_18->aValues[0],local_18->aValues[4],local_18->aValues[8],
                        local_18->aValues[2],local_18->aValues[6],local_18->aValues[10],
                        local_18->aValues[3],local_18->aValues[7],local_18->aValues[0xb]);
  local_ac = FixedMultiply(&local_b0,&local_20);
  Fixed_Copy(local_14->aValues + 7,&local_ac);
  local_bc = Matrix3x3_Determinant
                       (local_18->aValues[0],local_18->aValues[4],local_18->aValues[8],
                        local_18->aValues[1],local_18->aValues[5],local_18->aValues[9],
                        local_18->aValues[3],local_18->aValues[7],local_18->aValues[0xb]);
  local_b8 = FixedNegate(&local_bc);
  local_b4 = FixedMultiply(&local_b8,&local_20);
  Fixed_Copy(local_14->aValues + 0xb,&local_b4);
  local_c4 = Matrix3x3_Determinant
                       (local_18->aValues[0],local_18->aValues[4],local_18->aValues[8],
                        local_18->aValues[1],local_18->aValues[5],local_18->aValues[9],
                        local_18->aValues[2],local_18->aValues[6],local_18->aValues[10]);
  local_c0 = FixedMultiply(&local_c4,&local_20);
  Fixed_Copy(local_14->aValues + 0xf,&local_c0);
  return local_14;
}


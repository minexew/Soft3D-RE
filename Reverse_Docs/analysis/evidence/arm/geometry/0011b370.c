// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0011b370
// Existing name: Matrix4_Determinant
// Exact native signature: int __stdcall Matrix4_Determinant(Matrix4 * matrix)
// Body: 0x0011b370..0x0011b707
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0011be64", "name": "Matrix4_Invert"}]
// callees: [{"address": "000111e4", "name": "FixedAdd"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "00011608", "name": "FixedSubtract"}, {"address": "0011b708", "name": "Matrix3x3_Determinant"}]
// refs: ["0x00011158", "0x000111e4", "0x00011608", "0x0011b708"]


// Full Matrix4 determinant (formerly mislabeled Matrix3x3). Expands four 3x3 minors in native
// fixed-multiply/add/subtract order.

int Matrix4_Determinant(Matrix4 *matrix)

{
  int iVar1;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24 [2];
  Matrix4 *local_1c;
  
  local_1c = matrix;
  local_30 = Matrix3x3_Determinant
                       (matrix->aValues[5],matrix->aValues[9],matrix->aValues[0xd],
                        matrix->aValues[6],matrix->aValues[10],matrix->aValues[0xe],
                        matrix->aValues[7],matrix->aValues[0xb],matrix->aValues[0xf]);
  local_2c = FixedMultiply(local_1c->aValues,&local_30);
  local_38 = Matrix3x3_Determinant
                       (local_1c->aValues[4],local_1c->aValues[8],local_1c->aValues[0xc],
                        local_1c->aValues[6],local_1c->aValues[10],local_1c->aValues[0xe],
                        local_1c->aValues[7],local_1c->aValues[0xb],local_1c->aValues[0xf]);
  local_34 = FixedMultiply(local_1c->aValues + 1,&local_38);
  local_28 = FixedSubtract(&local_2c,&local_34);
  local_40 = Matrix3x3_Determinant
                       (local_1c->aValues[4],local_1c->aValues[8],local_1c->aValues[0xc],
                        local_1c->aValues[5],local_1c->aValues[9],local_1c->aValues[0xd],
                        local_1c->aValues[7],local_1c->aValues[0xb],local_1c->aValues[0xf]);
  local_3c = FixedMultiply(local_1c->aValues + 2,&local_40);
  local_24[0] = FixedAdd(&local_28,&local_3c);
  local_48 = Matrix3x3_Determinant
                       (local_1c->aValues[4],local_1c->aValues[8],local_1c->aValues[0xc],
                        local_1c->aValues[5],local_1c->aValues[9],local_1c->aValues[0xd],
                        local_1c->aValues[6],local_1c->aValues[10],local_1c->aValues[0xe]);
  local_44 = FixedMultiply(local_1c->aValues + 3,&local_48);
  iVar1 = FixedSubtract(local_24,&local_44);
  return iVar1;
}


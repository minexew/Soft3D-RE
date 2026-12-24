// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00128d5c
// Existing name: FixedVec3_TransformDirection
// Exact native signature: Vec3 * __stdcall FixedVec3_TransformDirection(Vec3 * output, Vec3 * input, Matrix4 * matrix)
// Body: 0x00128d5c..0x00128f4f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0007e2f0", "name": "CameraController_UpdateFirstPerson"}, {"address": "0007e6c8", "name": "CameraController_UpdateFreeLook"}, {"address": "000b5490", "name": "Plane_SetFromPointNormal"}]
// callees: [{"address": "000111e4", "name": "FixedAdd"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "00010d60", "name": "Fixed_Copy"}]
// refs: ["0x00010d60", "0x00011158", "0x000111e4"]


// Vec3 direction transform. Rows (0,4,8), (1,5,9), (2,6,10), no translation and no 64-bit dot
// accumulator.

Vec3 * FixedVec3_TransformDirection(Vec3 *output,Vec3 *input,Matrix4 *matrix)

{
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  undefined4 local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  undefined4 local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  undefined4 local_30;
  int local_2c;
  int local_28;
  Matrix4 *local_24;
  Vec3 *local_20;
  Vec3 *local_1c;
  
  local_28 = input->nX;
  local_2c = input->nY;
  local_24 = matrix;
  local_20 = input;
  local_1c = output;
  local_38 = FixedMultiply(matrix->aValues,&local_28);
  local_3c = FixedMultiply(local_24->aValues + 4,&local_2c);
  local_34 = FixedAdd(&local_38,&local_3c);
  local_40 = FixedMultiply(local_24->aValues + 8,&local_20->nZ);
  local_30 = FixedAdd(&local_34,&local_40);
  Fixed_Copy(&local_1c->nX,&local_30);
  local_4c = FixedMultiply(local_24->aValues + 1,&local_28);
  local_50 = FixedMultiply(local_24->aValues + 5,&local_2c);
  local_48 = FixedAdd(&local_4c,&local_50);
  local_54 = FixedMultiply(local_24->aValues + 9,&local_20->nZ);
  local_44 = FixedAdd(&local_48,&local_54);
  Fixed_Copy(&local_1c->nY,&local_44);
  local_60 = FixedMultiply(local_24->aValues + 2,&local_28);
  local_64 = FixedMultiply(local_24->aValues + 6,&local_2c);
  local_5c = FixedAdd(&local_60,&local_64);
  local_68 = FixedMultiply(local_24->aValues + 10,&local_20->nZ);
  local_58 = FixedAdd(&local_5c,&local_68);
  Fixed_Copy(&local_1c->nZ,&local_58);
  return local_1c;
}


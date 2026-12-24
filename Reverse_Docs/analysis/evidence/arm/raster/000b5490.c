// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000b5490
// Existing name: Plane_SetFromPointNormal
// Exact native signature: undefined __stdcall Plane_SetFromPointNormal(Vec3 * param_1, int * param_2, int param_3)
// Body: 0x000b5490..0x000b5513
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000b5144", "name": "Renderer_PrepareDrawState"}]
// callees: [{"address": "00011158", "name": "FixedMultiply"}, {"address": "00013968", "name": "FixedVec3_Negate"}, {"address": "00127b90", "name": "FixedVec3_Normalize"}, {"address": "00128d5c", "name": "FixedVec3_TransformDirection"}, {"address": "00010d60", "name": "Fixed_Copy"}]
// refs: ["0x00010d60", "0x00011158", "0x00013968", "0x00127b90", "0x00128d5c"]


void Plane_SetFromPointNormal(Vec3 *param_1,int *param_2,int param_3)

{
  int local_34;
  Vec3 VStack_30;
  int local_1c;
  int *local_18;
  Vec3 *local_14;
  
  local_1c = param_3;
  local_18 = param_2;
  local_14 = param_1;
  FixedVec3_TransformDirection(param_1,(Vec3 *)&param_1[1].nY,(Matrix4 *)param_2);
  FixedVec3_Negate(&VStack_30.nX,&local_14->nX);
  FixedVec3_Normalize(local_14,&VStack_30);
  local_34 = FixedMultiply(&local_14[2].nY,&local_1c);
  Fixed_Copy(&local_14[1].nX,&local_34);
  return;
}


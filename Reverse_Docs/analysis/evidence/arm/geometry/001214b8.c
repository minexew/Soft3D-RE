// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x001214b8
// Existing name: Matrix4_LookAtNegativeZ
// Exact native signature: Matrix4 * __stdcall Matrix4_LookAtNegativeZ(Matrix4 * output, Vec3 * position, Vec3 * target, Vec3 * up)
// Body: 0x001214b8..0x00121737
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000116c8", "name": "FixedNegate"}, {"address": "00127ec0", "name": "FixedVec3_Cross"}, {"address": "00127e84", "name": "FixedVec3_Dot"}, {"address": "00127b90", "name": "FixedVec3_Normalize"}, {"address": "00011054", "name": "FixedVec3_Subtract"}, {"address": "00013860", "name": "FixedVec3_Zero"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}]
// refs: ["0x00008000", "0x00010000", "0x00010d60", "0x00010d98", "0x00011054", "0x000116c8", "0x00013860", "0x00127b90", "0x00127e84", "0x00127ec0"]


// Negative-Z look-at variant. forward=normalize(position-target), right=normalize(up cross
// forward), cameraUp=forward cross right. No small-right fallback. Distinct uncalled native body
// recovered separately from 0x0012116c.

Matrix4 * Matrix4_LookAtNegativeZ(Matrix4 *output,Vec3 *position,Vec3 *target,Vec3 *up)

{
  undefined4 uStack_78;
  int local_74;
  undefined4 local_70;
  int local_6c;
  undefined4 local_68;
  int local_64;
  undefined4 local_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  Vec3 VStack_50;
  Vec3 VStack_40;
  Vec3 VStack_30;
  Vec3 *local_20;
  Vec3 *local_1c;
  Vec3 *local_18;
  Matrix4 *local_14;
  
  local_20 = up;
  local_1c = target;
  local_18 = position;
  local_14 = output;
  FixedVec3_Subtract(&VStack_30,position,target);
  FixedVec3_Normalize(&VStack_30,&VStack_30);
  FixedVec3_Zero(&VStack_40.nX);
  FixedVec3_Cross(&VStack_40,local_20,&VStack_30);
  FixedVec3_Normalize(&VStack_40,&VStack_40);
  FixedVec3_Zero(&VStack_50.nX);
  FixedVec3_Cross(&VStack_50,&VStack_30,&VStack_40);
  Fixed_Copy(local_14->aValues,&VStack_40.nX);
  Fixed_Copy(local_14->aValues + 1,&VStack_50.nX);
  Fixed_Copy(local_14->aValues + 2,&VStack_30.nX);
  Fixed_Set(&uStack_54,0);
  Fixed_Copy(local_14->aValues + 3,&uStack_54);
  Fixed_Copy(local_14->aValues + 4,&VStack_40.nY);
  Fixed_Copy(local_14->aValues + 5,&VStack_50.nY);
  Fixed_Copy(local_14->aValues + 6,&VStack_30.nY);
  Fixed_Set(&uStack_58,0);
  Fixed_Copy(local_14->aValues + 7,&uStack_58);
  Fixed_Copy(local_14->aValues + 8,&VStack_40.nZ);
  Fixed_Copy(local_14->aValues + 9,&VStack_50.nZ);
  Fixed_Copy(local_14->aValues + 10,&VStack_30.nZ);
  Fixed_Set(&uStack_5c,0);
  Fixed_Copy(local_14->aValues + 0xb,&uStack_5c);
  local_64 = FixedVec3_Dot(&VStack_40,local_18);
  local_60 = FixedNegate(&local_64);
  Fixed_Copy(local_14->aValues + 0xc,&local_60);
  local_6c = FixedVec3_Dot(&VStack_50,local_18);
  local_68 = FixedNegate(&local_6c);
  Fixed_Copy(local_14->aValues + 0xd,&local_68);
  local_74 = FixedVec3_Dot(&VStack_30,local_18);
  local_70 = FixedNegate(&local_74);
  Fixed_Copy(local_14->aValues + 0xe,&local_70);
  Fixed_Set(&uStack_78,0x10000);
  Fixed_Copy(local_14->aValues + 0xf,&uStack_78);
  return local_14;
}


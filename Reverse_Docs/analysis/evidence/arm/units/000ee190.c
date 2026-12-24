// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000ee190
// Existing name: ObjectGroup_UpdateTransforms
// Exact native signature: void __stdcall ObjectGroup_UpdateTransforms(ObjectGroup * this)
// Body: 0x000ee190..0x000ee483
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0008c700", "name": "BullyDay3_Update"}, {"address": "00023f0c", "name": "BullyDay5_Update"}, {"address": "00021780", "name": "DarkKen_Update"}, {"address": "0007388c", "name": "Enemy_Update"}, {"address": "00092c0c", "name": "FatMaid_Update"}, {"address": "0001bb98", "name": "Lord_Update"}, {"address": "000124b8", "name": "Victor_Update"}, {"address": "000d9c54", "name": "VisUnit_Update"}]
// callees: [{"address": "00010f08", "name": "FixedVec3_Copy"}, {"address": "00128944", "name": "FixedVec3_TransformMatrix"}, {"address": "00013860", "name": "FixedVec3_Zero"}, {"address": "000ec4a4", "name": "Matrix4_BuildFromAxes"}, {"address": "0011d62c", "name": "Matrix4_Translate"}, {"address": "0011b874", "name": "Matrix4_Transpose"}, {"address": "00050ec8", "name": "Matrix4_Zero"}, {"address": "0002205c", "name": "ObjectBounds_Copy"}, {"address": "00126a20", "name": "ObjectBounds_Expand"}, {"address": "00013c44", "name": "ObjectBounds_Zero"}, {"address": "00022154", "name": "Object_SetModelMatrix"}]
// refs: ["0x00010f08", "0x00013860", "0x00013c44", "0x0002205c", "0x00022154", "0x00050ec8", "0x000ec4a4", "0x000ee234", "0x000ee244", "0x000ee404", "0x000ee47c", "0x0011b874", "0x0011d62c", "0x00126a20", "0x00128944"]


// Group transform. Build matrix from object zero X/Y/Z axes, transpose, add unit position, copy
// matrix and recompute world bounds for EVERY object. VisUnit then samples depth/LOD; no
// selected-LOD substitution occurs here.

void ObjectGroup_UpdateTransforms(ObjectGroup *this)

{
  int local_dc;
  Vec3 *local_d8;
  int local_d4;
  ObjectBounds OStack_d0;
  Vec3 VStack_b8;
  Vec3 VStack_ac;
  Vec3 VStack_a0;
  Vec3 VStack_94;
  Vec3 VStack_88;
  Vec3 VStack_7c;
  Vec3 VStack_70;
  Vec3 VStack_64;
  Matrix4 MStack_58;
  Object *local_18;
  ObjectGroup *local_14;
  
  local_18 = this->aObjects[0];
  local_14 = this;
  Matrix4_Zero(MStack_58.aValues);
  Matrix4_BuildFromAxes(&MStack_58,&local_18->axisX,&local_18->axisY,&local_18->axisZ);
  Matrix4_Transpose(&MStack_58,&MStack_58);
  Matrix4_Translate(&MStack_58,(local_18->position).nX,(local_18->position).nY,
                    (local_18->position).nZ);
  local_d8 = &VStack_b8;
  for (local_dc = 7; local_dc != -1; local_dc = local_dc + -1) {
    FixedVec3_Zero(&local_d8->nX);
    local_d8 = local_d8 + 1;
  }
  FixedVec3_TransformMatrix(&VStack_b8,local_18->aLocalCorners,&MStack_58);
  FixedVec3_TransformMatrix(&VStack_ac,local_18->aLocalCorners + 1,&MStack_58);
  FixedVec3_TransformMatrix(&VStack_a0,local_18->aLocalCorners + 2,&MStack_58);
  FixedVec3_TransformMatrix(&VStack_94,local_18->aLocalCorners + 3,&MStack_58);
  FixedVec3_TransformMatrix(&VStack_88,local_18->aLocalCorners + 4,&MStack_58);
  FixedVec3_TransformMatrix(&VStack_7c,local_18->aLocalCorners + 5,&MStack_58);
  FixedVec3_TransformMatrix(&VStack_70,local_18->aLocalCorners + 6,&MStack_58);
  FixedVec3_TransformMatrix(&VStack_64,local_18->aLocalCorners + 7,&MStack_58);
  ObjectBounds_Zero((undefined4 *)&OStack_d0);
  FixedVec3_Copy((undefined4 *)&OStack_d0,&VStack_b8.nX);
  FixedVec3_Copy(&OStack_d0.maximum.nX,&VStack_b8.nX);
  ObjectBounds_Expand(&VStack_ac,&OStack_d0);
  ObjectBounds_Expand(&VStack_a0,&OStack_d0);
  ObjectBounds_Expand(&VStack_94,&OStack_d0);
  ObjectBounds_Expand(&VStack_88,&OStack_d0);
  ObjectBounds_Expand(&VStack_7c,&OStack_d0);
  ObjectBounds_Expand(&VStack_70,&OStack_d0);
  ObjectBounds_Expand(&VStack_64,&OStack_d0);
  for (local_d4 = 0; local_d4 < local_14->nCount; local_d4 = local_d4 + 1) {
    ObjectBounds_Copy((undefined4 *)&local_14->aObjects[local_d4]->worldBounds,
                      (undefined4 *)&OStack_d0);
    Object_SetModelMatrix(local_14->aObjects[local_d4],&MStack_58);
  }
  return;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000ea96c
// Existing name: Object_UpdateTransform
// Exact native signature: void __stdcall Object_UpdateTransform(Object * this)
// Body: 0x000ea96c..0x000eaccb
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 230, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:230", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0004b78c", "name": "AboutDlg_PrepareModelRenderer"}, {"address": "000fd790", "name": "BspUnit_Submit"}, {"address": "0010f838", "name": "Bsp_LoadModels"}, {"address": "00021780", "name": "DarkKen_Update"}, {"address": "00092f4c", "name": "FatMaid_UpdateProjectile"}, {"address": "0005f388", "name": "GameUIDlg_PrepareItemModels"}, {"address": "000167b0", "name": "Lord_Spawn"}, {"address": "0001bb98", "name": "Lord_Update"}, {"address": "00044b74", "name": "MyGameUnitMgr_AddThing"}, {"address": "0002716c", "name": "Sword_Update"}, {"address": "000d98c0", "name": "VisUnit_SetDirection"}, {"address": "00010080", "name": "Worm_Spawn"}]
// callees: [{"address": "00010f08", "name": "FixedVec3_Copy"}, {"address": "00128944", "name": "FixedVec3_TransformMatrix"}, {"address": "00013860", "name": "FixedVec3_Zero"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "000ec4a4", "name": "Matrix4_BuildFromAxes"}, {"address": "00022184", "name": "Matrix4_Copy"}, {"address": "0011d2d4", "name": "Matrix4_Scale"}, {"address": "0011d62c", "name": "Matrix4_Translate"}, {"address": "0011b874", "name": "Matrix4_Transpose"}, {"address": "00126a20", "name": "ObjectBounds_Expand"}]
// refs: ["0x00008000", "0x00010000", "0x00010d98", "0x00010f08", "0x00013860", "0x00022184", "0x000ea994", "0x000eaa08", "0x000eaa44", "0x000eaaa4", "0x000eaab4", "0x000eacc4", "0x000ec4a4", "0x0011b874", "0x0011d2d4", "0x0011d62c", "0x00126a20", "0x00128944"]


// Build the model matrix from local X/Y/Z axes and position. SBP supplies position,Z,X,Y to
// Object+0x18..+0x44. Matrix4_BuildFromAxes receives +0x30(X),+0x3c(Y),+0x24(Z), then the transpose
// at 0xeaa40 produces direct axis columns. Matrix4_Translate adds position to elements 12..14.
// Normal mode transforms eight local corners into the world AABB. The portable direct-axis-column
// builder must not apply a second transpose.

void Object_UpdateTransform(Object *this)

{
  int local_80;
  Vec3 *local_7c;
  Vec3 VStack_78;
  Vec3 VStack_6c;
  Vec3 VStack_60;
  Vec3 VStack_54;
  Vec3 VStack_48;
  Vec3 VStack_3c;
  Vec3 VStack_30;
  Vec3 VStack_24;
  int local_18;
  Object *local_14;
  
  if (this->pModel != (void *)0x0) {
    local_14 = this;
    if (this->bExternalTransformEnabled == 0) {
                    // Normal path: build interleaved axes, then transpose once.
      Matrix4_BuildFromAxes(&this->modelMatrix,&this->axisX,&this->axisY,&this->axisZ);
                    // After this call elements 0..2=X, 4..6=Y, 8..10=Z (direct axis columns).
      Matrix4_Transpose(&local_14->modelMatrix,&local_14->modelMatrix);
    }
    else {
      Matrix4_Copy(&this->modelMatrix,(Matrix4 *)(this->pExternalTransform[4].aValues + 9));
      Fixed_Set(&local_18,0x10000);
      Matrix4_Scale(&local_14->modelMatrix,local_14->nAxisLengthX,local_14->nAxisLengthY,local_18);
    }
    Matrix4_Translate(&local_14->modelMatrix,(local_14->position).nX,(local_14->position).nY,
                      (local_14->position).nZ);
    if (local_14->bExternalTransformEnabled == 0) {
      local_7c = &VStack_78;
      for (local_80 = 7; local_80 != -1; local_80 = local_80 + -1) {
        FixedVec3_Zero(&local_7c->nX);
        local_7c = local_7c + 1;
      }
      FixedVec3_TransformMatrix(&VStack_78,local_14->aLocalCorners,&local_14->modelMatrix);
      FixedVec3_TransformMatrix(&VStack_6c,local_14->aLocalCorners + 1,&local_14->modelMatrix);
      FixedVec3_TransformMatrix(&VStack_60,local_14->aLocalCorners + 2,&local_14->modelMatrix);
      FixedVec3_TransformMatrix(&VStack_54,local_14->aLocalCorners + 3,&local_14->modelMatrix);
      FixedVec3_TransformMatrix(&VStack_48,local_14->aLocalCorners + 4,&local_14->modelMatrix);
      FixedVec3_TransformMatrix(&VStack_3c,local_14->aLocalCorners + 5,&local_14->modelMatrix);
      FixedVec3_TransformMatrix(&VStack_30,local_14->aLocalCorners + 6,&local_14->modelMatrix);
      FixedVec3_TransformMatrix(&VStack_24,local_14->aLocalCorners + 7,&local_14->modelMatrix);
      FixedVec3_Copy((undefined4 *)&local_14->worldBounds,&VStack_78.nX);
      FixedVec3_Copy(&(local_14->worldBounds).maximum.nX,&VStack_78.nX);
      ObjectBounds_Expand(&VStack_6c,&local_14->worldBounds);
      ObjectBounds_Expand(&VStack_60,&local_14->worldBounds);
      ObjectBounds_Expand(&VStack_54,&local_14->worldBounds);
      ObjectBounds_Expand(&VStack_48,&local_14->worldBounds);
      ObjectBounds_Expand(&VStack_3c,&local_14->worldBounds);
      ObjectBounds_Expand(&VStack_30,&local_14->worldBounds);
      ObjectBounds_Expand(&VStack_24,&local_14->worldBounds);
    }
  }
  return;
}


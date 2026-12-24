// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e6238
// Existing name: PhysicUnit_UpdateShadow
// Exact native signature: void __stdcall PhysicUnit_UpdateShadow(PhysicUnit * this)
// Body: 0x000e6238..0x000e64b7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0008c700", "name": "BullyDay3_Update"}, {"address": "00023f0c", "name": "BullyDay5_Update"}, {"address": "00021780", "name": "DarkKen_Update"}, {"address": "0007388c", "name": "Enemy_Update"}, {"address": "00092c0c", "name": "FatMaid_Update"}, {"address": "0001bb98", "name": "Lord_Update"}, {"address": "000e64b8", "name": "PhysicUnit_Update"}, {"address": "0003b4a4", "name": "Player_Update"}, {"address": "000124b8", "name": "Victor_Update"}]
// callees: [{"address": "00011378", "name": "Bsp_Trace"}, {"address": "000499c0", "name": "CompareIntNotEqual"}, {"address": "00013af4", "name": "FixedAddAssign"}, {"address": "000112c4", "name": "FixedVec3_CopyCtor"}, {"address": "00013968", "name": "FixedVec3_Negate"}, {"address": "00127b90", "name": "FixedVec3_Normalize"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "000117d4", "name": "Fixed_SubtractAssign"}, {"address": "00123820", "name": "Matrix4_SetPlaneProjection"}, {"address": "00050ec8", "name": "Matrix4_Zero"}, {"address": "000e78a8", "name": "PhysicUnit_UpdateShadowTransform"}, {"address": "000e7a34", "name": "Renderer_ResetFogParameters"}, {"address": "000e7980", "name": "Vec4_FromVec3"}, {"address": "000e7908", "name": "Vec4_Set"}]
// refs: ["0x00000000<0x00140000", "0x00008000", "0x00010000", "0x00010d98", "0x000112c4", "0x00011378", "0x000117d4", "0x00013968", "0x00013af4", "0x00020000", "0x000499c0", "0x00050ec8", "0x000e6390", "0x000e6430", "0x000e64a0", "0x000e64b0", "0x000e78a8", "0x000e7908", "0x000e7980", "0x000e7a34", "0x00123820", "0x00127b90", "0x00140000"]


// Traces from +2 to -20 in Y and builds the shadow matrix from the hit plane.

void PhysicUnit_UpdateShadow(PhysicUnit *this)

{
  bool bVar1;
  bool bVar2;
  int *piVar3;
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
  Vec3 VStack_f0;
  Vec3 local_e0;
  Matrix4 MStack_d0;
  int iStack_90;
  int iStack_8c;
  int iStack_88;
  Plane *local_84;
  undefined1 auStack_80 [52];
  int iStack_4c;
  Vec3 VStack_48;
  int iStack_34;
  Vec3 VStack_30;
  PhysicUnit *local_1c;
  
  local_1c = this;
  FixedVec3_CopyCtor(&VStack_30,&(this->base_VisUnit).base_GameUnit.position);
  Fixed_Set(&iStack_34,0x20000);
  FixedAddAssign(&VStack_30.nY,&iStack_34);
  FixedVec3_CopyCtor(&VStack_48,&(local_1c->base_VisUnit).base_GameUnit.position);
  Fixed_Set(&iStack_4c,0x140000);
  Fixed_SubtractAssign(&VStack_48.nY,&iStack_4c);
  Bsp_Trace((BspTraceResult *)auStack_80,local_1c->pBsp,&VStack_30,&VStack_48,
            &(local_1c->base_VisUnit).base_GameUnit.localBounds);
  local_84 = (Plane *)(auStack_80 + 0x10);
  if ((local_1c->base_VisUnit).bShadowEnabled == 0) {
    return;
  }
  bVar1 = false;
  Fixed_Set(&iStack_88,0);
  bVar2 = CompareIntNotEqual((int *)local_84,&iStack_88);
  if (!bVar2) {
    Fixed_Set(&iStack_8c,0);
    bVar2 = CompareIntNotEqual(&(local_84->vNormal).nY,&iStack_8c);
    if (!bVar2) {
      Fixed_Set(&iStack_90,0);
      bVar2 = CompareIntNotEqual(&(local_84->vNormal).nZ,&iStack_90);
      if (!bVar2) goto LAB_000e6398;
    }
  }
  bVar1 = true;
LAB_000e6398:
  if (bVar1) {
    Matrix4_Zero(MStack_d0.aValues);
    if ((local_1c->base_VisUnit).pShadowObject == (Object *)0x0) {
      Fixed_Set(&local_f4,0);
      Fixed_Set(&local_f8,0x10000);
      Fixed_Set(&local_fc,0);
      Fixed_Set(&local_100,0);
      Vec4_Set(&VStack_f0.nX,local_f4,local_f8,local_fc,local_100);
      Matrix4_SetPlaneProjection(&MStack_d0,&VStack_f0,local_84);
    }
    else {
      piVar3 = (int *)Renderer_ResetFogParameters((int)local_1c->pBsp);
      FixedVec3_Negate(&local_e0.nX,piVar3);
      local_e0.nX = local_e0.nX >> 1;
      local_e0.nZ = local_e0.nZ >> 1;
      FixedVec3_Normalize(&local_e0,&local_e0);
      Vec4_FromVec3(&VStack_f0.nX,&local_e0.nX);
      Matrix4_SetPlaneProjection(&MStack_d0,&VStack_f0,local_84);
    }
    PhysicUnit_UpdateShadowTransform(local_1c,&MStack_d0);
  }
  return;
}


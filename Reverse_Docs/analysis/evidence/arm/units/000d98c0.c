// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000d98c0
// Existing name: VisUnit_SetDirection
// Exact native signature: void __stdcall VisUnit_SetDirection(VisUnit * this, Vec3 * direction)
// Body: 0x000d98c0..0x000d9c53
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "0001155c", "name": "FixedAbs"}, {"address": "0001de6c", "name": "FixedLess"}, {"address": "00010f08", "name": "FixedVec3_Copy"}, {"address": "000112c4", "name": "FixedVec3_CopyCtor"}, {"address": "00127ec0", "name": "FixedVec3_Cross"}, {"address": "00127b90", "name": "FixedVec3_Normalize"}, {"address": "000110d8", "name": "FixedVec3_Scale"}, {"address": "00010ff0", "name": "FixedVec3_Set"}, {"address": "00013860", "name": "FixedVec3_Zero"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "00010ec8", "name": "ObjectGroup_GetObject"}, {"address": "000ea96c", "name": "Object_UpdateTransform"}]
// refs: ["0x00008000", "0x00010000", "0x00010d60", "0x00010d98", "0x00010ec8", "0x00010f08", "0x00010ff0", "0x000110d8", "0x000112c4", "0x0001155c", "0x00013860", "0x0001de6c", "0x000d9964", "0x000d99b8", "0x000d9c4c", "0x000ea96c", "0x00127b90", "0x00127ec0"]


// SetDirection uses object group slot zero, not the selected LOD. Near-zero abs(X) and abs(Z) below
// 0x28f retain existing axes and only update transforms; otherwise flatten Y, normalize forward,
// and build right/up/forward. Shadow object follows only when enabled.
// 
// P12-K02: SetDirection preserves axes for near-zero X/Z input at 0xd98e0-0xd9984. Otherwise
// normalized forward/right/world-up are multiplied by the PRIOR stored axisLengthZ/X/Y at
// 0xd9a68-0xd9c40, copied without recomputing those lengths, then transforms update. Portable
// RestoreAxes now preserves this distinction for primary and shadow objects.

void VisUnit_SetDirection(VisUnit *this,Vec3 *direction)

{
  bool bVar1;
  bool bVar2;
  Object *pOVar3;
  Object *pOVar4;
  Vec3 VStack_88;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  Vec3 VStack_68;
  Vec3 VStack_58;
  undefined4 uStack_44;
  Vec3 VStack_40;
  int iStack_30;
  int local_2c;
  int iStack_28;
  int local_24;
  Vec3 *local_20;
  VisUnit *local_1c;
  
  bVar1 = false;
  local_20 = direction;
  local_1c = this;
  local_24 = FixedAbs(&direction->nX);
  Fixed_Set(&iStack_28,0x28f);
  bVar2 = FixedLess(&local_24,&iStack_28);
  if (bVar2) {
    local_2c = FixedAbs(&local_20->nZ);
    Fixed_Set(&iStack_30,0x28f);
    bVar2 = FixedLess(&local_2c,&iStack_30);
    if (bVar2) {
      bVar1 = true;
    }
  }
  if (bVar1) {
    pOVar3 = ObjectGroup_GetObject(local_1c->pObjectGroup,0);
    Object_UpdateTransform(pOVar3);
    if ((local_1c->bShadowEnabled != 0) && (local_1c->pShadowObject != (Object *)0x0)) {
      Object_UpdateTransform(local_1c->pShadowObject);
    }
  }
  else {
    FixedVec3_CopyCtor(&VStack_40,local_20);
    Fixed_Set(&uStack_44,0);
    Fixed_Copy(&VStack_40.nY,&uStack_44);
    FixedVec3_Normalize(&VStack_40,&VStack_40);
    FixedVec3_Zero(&VStack_58.nX);
    Fixed_Set(&local_6c,0);
    Fixed_Set(&local_70,0x10000);
    Fixed_Set(&local_74,0);
    FixedVec3_Set(&VStack_68.nX,local_6c,local_70,local_74);
    FixedVec3_Cross(&VStack_58,&VStack_68,&VStack_40);
    FixedVec3_Normalize(&VStack_58,&VStack_58);
    pOVar3 = ObjectGroup_GetObject(local_1c->pObjectGroup,0);
    pOVar4 = ObjectGroup_GetObject(local_1c->pObjectGroup,0);
    FixedVec3_Scale(&VStack_88,&VStack_58,pOVar4->nAxisLengthX);
    FixedVec3_Copy(&(pOVar3->axisX).nX,&VStack_88.nX);
    pOVar3 = ObjectGroup_GetObject(local_1c->pObjectGroup,0);
    pOVar4 = ObjectGroup_GetObject(local_1c->pObjectGroup,0);
    FixedVec3_Scale(&VStack_88,&VStack_68,pOVar4->nAxisLengthY);
    FixedVec3_Copy(&(pOVar3->axisY).nX,&VStack_88.nX);
    pOVar3 = ObjectGroup_GetObject(local_1c->pObjectGroup,0);
    pOVar4 = ObjectGroup_GetObject(local_1c->pObjectGroup,0);
    FixedVec3_Scale(&VStack_88,&VStack_40,pOVar4->nAxisLengthZ);
    FixedVec3_Copy(&(pOVar3->axisZ).nX,&VStack_88.nX);
    pOVar3 = ObjectGroup_GetObject(local_1c->pObjectGroup,0);
    Object_UpdateTransform(pOVar3);
    if ((local_1c->bShadowEnabled != 0) && (local_1c->pShadowObject != (Object *)0x0)) {
      pOVar3 = ObjectGroup_GetObject(local_1c->pObjectGroup,0);
      FixedVec3_Scale(&VStack_88,&VStack_58,pOVar3->nAxisLengthX);
      FixedVec3_Copy(&(local_1c->pShadowObject->axisX).nX,&VStack_88.nX);
      pOVar3 = ObjectGroup_GetObject(local_1c->pObjectGroup,0);
      FixedVec3_Scale(&VStack_88,&VStack_68,pOVar3->nAxisLengthY);
      FixedVec3_Copy(&(local_1c->pShadowObject->axisY).nX,&VStack_88.nX);
      pOVar3 = ObjectGroup_GetObject(local_1c->pObjectGroup,0);
      FixedVec3_Scale(&VStack_88,&VStack_40,pOVar3->nAxisLengthZ);
      FixedVec3_Copy(&(local_1c->pShadowObject->axisZ).nX,&VStack_88.nX);
      Object_UpdateTransform(local_1c->pShadowObject);
    }
  }
  return;
}


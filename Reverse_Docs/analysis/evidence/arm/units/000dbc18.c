// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000dbc18
// Existing name: Things_Update
// Exact native signature: void __stdcall Things_Update(Things * this)
// Body: 0x000dbc18..0x000dbf3b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00082688", "name": "Breakable_Update"}, {"address": "0003f97c", "name": "Pickable_Update"}, {"address": "0003246c", "name": "Pushable_Update"}]
// callees: [{"address": "00011378", "name": "Bsp_Trace"}, {"address": "00013af4", "name": "FixedAddAssign"}, {"address": "00010f08", "name": "FixedVec3_Copy"}, {"address": "000112c4", "name": "FixedVec3_CopyCtor"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "000117d4", "name": "Fixed_SubtractAssign"}, {"address": "000ef95c", "name": "GameUnitManager_RemoveUnit"}, {"address": "0002205c", "name": "ObjectBounds_Copy"}, {"address": "00010ec8", "name": "ObjectGroup_GetObject"}, {"address": "00010e4c", "name": "Object_GetMaterial"}, {"address": "00022320", "name": "Object_GetModelMatrix"}, {"address": "00022154", "name": "Object_SetModelMatrix"}, {"address": "000e64b8", "name": "PhysicUnit_Update"}]
// refs: ["0x00010d98", "0x00010e4c", "0x00010ec8", "0x00010f08", "0x000112c4", "0x00011378", "0x000117d4", "0x00013af4", "0x0002205c", "0x00022154", "0x00022320", "0x000c0000", "0x000dbcf8", "0x000dbd04", "0x000dbd78", "0x000dbdb8", "0x000dbdf8", "0x000dbe38", "0x000dbe40", "0x000dbf18", "0x000e64b8", "0x000ef95c"]


// Things update. Destruction increments 16-bit timer using LDRH/add/STRH but reloads timer and
// duration with LDRSH for thresholds and equality. During destruction, object zero
// position/X/Y/Z/model matrix are copied to alternate object; selected primary world bounds feed
// collision bounds.

void Things_Update(Things *this)

{
  int iVar1;
  Object *pOVar2;
  Matrix4 *matrix;
  BspTraceResult BStack_78;
  int iStack_44;
  Vec3 VStack_40;
  int iStack_2c;
  Vec3 VStack_28;
  Things *local_14;
  
  local_14 = this;
  if (this->nPlacedOnGround == 0) {
    FixedVec3_CopyCtor(&VStack_28,&(this->base_PhysicUnit).base_VisUnit.base_GameUnit.position);
    Fixed_Set(&iStack_2c,0x80000);
    FixedAddAssign(&VStack_28.nY,&iStack_2c);
    FixedVec3_CopyCtor(&VStack_40,&(local_14->base_PhysicUnit).base_VisUnit.base_GameUnit.position);
    Fixed_Set(&iStack_44,0xc0000);
    Fixed_SubtractAssign(&VStack_40.nY,&iStack_44);
    Bsp_Trace(&BStack_78,(local_14->base_PhysicUnit).pBsp,&VStack_28,&VStack_40,
              &(local_14->base_PhysicUnit).base_VisUnit.base_GameUnit.localBounds);
    if (BStack_78.nStartSolid != 0) {
      FixedVec3_Copy(&(local_14->base_PhysicUnit).base_VisUnit.base_GameUnit.position.nX,
                     (undefined4 *)&BStack_78);
    }
    local_14->nPlacedOnGround = 1;
  }
  if (local_14->nDestroying == 0) {
    PhysicUnit_Update(&local_14->base_PhysicUnit);
  }
  else {
    local_14->nDestructionTimer = local_14->nDestructionTimer + 1;
                    // LDRSH timer after 16-bit increment; later duration loads are also signed
                    // halfwords.
    if (local_14->nDestructionDuration + -6 <= (int)local_14->nDestructionTimer) {
      iVar1 = Object_GetMaterial((int)local_14->pAlternateObject,0);
      *(undefined4 *)(iVar1 + 0x28) = 3;
    }
    if (local_14->nDestructionDuration + -4 <= (int)local_14->nDestructionTimer) {
      iVar1 = Object_GetMaterial((int)local_14->pAlternateObject,0);
      *(undefined4 *)(iVar1 + 0x28) = 2;
    }
    if (local_14->nDestructionDuration + -2 <= (int)local_14->nDestructionTimer) {
      iVar1 = Object_GetMaterial((int)local_14->pAlternateObject,0);
      *(undefined4 *)(iVar1 + 0x28) = 1;
    }
    if (local_14->nDestructionTimer == local_14->nDestructionDuration) {
      GameUnitManager_RemoveUnit
                ((local_14->base_PhysicUnit).pUnitManager,(GameUnit *)local_14,2,'\x01');
      return;
    }
  }
  if (local_14->nDestroying != 0) {
    pOVar2 = ObjectGroup_GetObject((local_14->base_PhysicUnit).base_VisUnit.pObjectGroup,0);
    FixedVec3_Copy(&(local_14->pAlternateObject->position).nX,&(pOVar2->position).nX);
    pOVar2 = ObjectGroup_GetObject((local_14->base_PhysicUnit).base_VisUnit.pObjectGroup,0);
    FixedVec3_Copy(&(local_14->pAlternateObject->axisX).nX,&(pOVar2->axisX).nX);
    pOVar2 = ObjectGroup_GetObject((local_14->base_PhysicUnit).base_VisUnit.pObjectGroup,0);
    FixedVec3_Copy(&(local_14->pAlternateObject->axisY).nX,&(pOVar2->axisY).nX);
    pOVar2 = ObjectGroup_GetObject((local_14->base_PhysicUnit).base_VisUnit.pObjectGroup,0);
    FixedVec3_Copy(&(local_14->pAlternateObject->axisZ).nX,&(pOVar2->axisZ).nX);
    pOVar2 = ObjectGroup_GetObject((local_14->base_PhysicUnit).base_VisUnit.pObjectGroup,0);
    matrix = Object_GetModelMatrix(pOVar2);
    Object_SetModelMatrix(local_14->pAlternateObject,matrix);
  }
  ObjectBounds_Copy((undefined4 *)
                    &(local_14->base_PhysicUnit).base_VisUnit.base_GameUnit.collisionBounds,
                    (undefined4 *)
                    &((local_14->base_PhysicUnit).base_VisUnit.pPrimaryObject)->worldBounds);
  return;
}


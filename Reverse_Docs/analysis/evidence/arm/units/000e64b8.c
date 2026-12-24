// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e64b8
// Existing name: PhysicUnit_Update
// Exact native signature: void __stdcall PhysicUnit_Update(PhysicUnit * this)
// Body: 0x000e64b8..0x000e6b77
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0007388c", "name": "Enemy_Update"}, {"address": "0003b4a4", "name": "Player_Update"}, {"address": "000dbc18", "name": "Things_Update"}]
// callees: [{"address": "0003e608", "name": "BspTraceResult_Assign"}, {"address": "000fe2cc", "name": "Bsp_GetLightIntensity"}, {"address": "00011378", "name": "Bsp_Trace"}, {"address": "00013af4", "name": "FixedAddAssign"}, {"address": "000e7a88", "name": "FixedShiftLeft"}, {"address": "00013be0", "name": "FixedVec3_AddAssign"}, {"address": "00010f08", "name": "FixedVec3_Copy"}, {"address": "000112c4", "name": "FixedVec3_CopyCtor"}, {"address": "001282cc", "name": "FixedVec3_RotateY"}, {"address": "0012ab14", "name": "FixedVec3_Slide"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "000117d4", "name": "Fixed_SubtractAssign"}, {"address": "0002205c", "name": "ObjectBounds_Copy"}, {"address": "00011278", "name": "ObjectBounds_CopyCtor"}, {"address": "00013b30", "name": "ObjectBounds_Translate"}, {"address": "000e75f4", "name": "PhysicUnit_CheckGround"}, {"address": "000e7ad0", "name": "PhysicUnit_IsOnGround"}, {"address": "000e6238", "name": "PhysicUnit_UpdateShadow"}, {"address": "000d9c54", "name": "VisUnit_Update"}]
// refs: ["0x00010d60", "0x00010d98", "0x00010f08", "0x00011278", "0x000112c4", "0x00011378", "0x000117d4", "0x00013af4", "0x00013b30", "0x00013be0", "0x0002205c", "0x0003e608", "0x000d9c54", "0x000e6238", "0x000e6548", "0x000e6590", "0x000e6604", "0x000e6674", "0x000e6700", "0x000e673c", "0x000e6758", "0x000e678c", "0x000e67c0", "0x000e67f4", "0x000e69bc", "0x000e69c8", "0x000e69f4", "0x000e6a28", "0x000e6a5c", "0x000e6a90", "0x000e6b08", "0x000e75f4", "0x000e7a88", "0x000e7ad0", "0x000fe2cc", "0x001282cc", "0x0012ab14"]


// Physics update order verified. Yaw path uses LDRSH at 0x000e6594, copies current primary
// Object+0x24 stored Z axis, rotates it and calls virtual SetDirection. It does not read
// modelMatrix entries 8..10 or substitute +Z for zero.

void PhysicUnit_Update(PhysicUnit *this)

{
  bool bVar1;
  int iStack_98;
  Fixed local_94;
  BspTraceResult BStack_90;
  int iStack_60;
  int iStack_5c;
  int iStack_58;
  int iStack_54;
  UnitBounds UStack_50;
  int iStack_34;
  int local_30;
  int iStack_2c;
  Vec3 VStack_28;
  PhysicUnit *local_14;
  
  this->aAxisCollision[2] = 0;
  this->aAxisCollision[1] = 0;
  this->aAxisCollision[0] = 0;
  local_14 = this;
  FixedVec3_Copy(&(this->previousPosition).nX,&(this->base_VisUnit).base_GameUnit.position.nX);
  bVar1 = PhysicUnit_IsOnGround(local_14);
  if ((!bVar1) && ((local_14->dwPhysicsFlags & 1) != 0)) {
    Fixed_SubtractAssign(&(local_14->velocity).nY,&local_14->friction);
  }
  if (((local_14->dwPhysicsFlags >> 8 ^ 1) & 1) != 0) {
    (**(code **)((int)(local_14->base_VisUnit).base_GameUnit.base_MsgReceiverInterface.pVtable +
                0x3c))(local_14,&local_14->velocity);
  }
  if (local_14->nYawVelocity != 0) {
                    // Load current primary then add Object+0x24: stored Z axis is the yaw input.
    FixedVec3_CopyCtor(&VStack_28,&((local_14->base_VisUnit).pPrimaryObject)->axisZ);
    FixedVec3_RotateY(&VStack_28,&VStack_28,local_14->nYawVelocity);
    (**(code **)((int)(local_14->base_VisUnit).base_GameUnit.base_MsgReceiverInterface.pVtable +
                0x3c))(local_14,&VStack_28);
    local_14->nYawVelocity = 0;
  }
  if ((local_14->dwPhysicsFlags >> 1 & 1) == 0) {
    if ((local_14->dwPhysicsFlags & 0xe0) == 0) {
      FixedVec3_AddAssign(&(local_14->base_VisUnit).base_GameUnit.position.nX,
                          &(local_14->velocity).nX);
    }
    if ((local_14->dwPhysicsFlags >> 5 & 1) != 0) {
      Fixed_Copy(&(local_14->base_VisUnit).base_GameUnit.position.nX,
                 &(local_14->previousPosition).nX);
    }
    if ((local_14->dwPhysicsFlags >> 6 & 1) != 0) {
      Fixed_Copy(&(local_14->base_VisUnit).base_GameUnit.position.nY,
                 &(local_14->previousPosition).nY);
    }
    if ((local_14->dwPhysicsFlags >> 7 & 1) != 0) {
      Fixed_Copy(&(local_14->base_VisUnit).base_GameUnit.position.nZ,
                 &(local_14->previousPosition).nZ);
    }
  }
  else {
    if ((((local_14->dwPhysicsFlags >> 9 ^ 1) & 1) != 0) &&
       (bVar1 = PhysicUnit_IsOnGround(local_14), bVar1)) {
      FixedVec3_Slide(&local_14->velocity,&local_14->velocity,&(local_14->groundTrace).planeNormal);
    }
    if (((((local_14->dwPhysicsFlags >> 3 & 1) != 0) &&
         (((local_14->dwPhysicsFlags >> 6 ^ 1) & 1) != 0)) &&
        (bVar1 = PhysicUnit_IsOnGround(local_14), bVar1)) &&
       ((local_14->dwPhysicsFlags >> 4 & 1) != 0)) {
      Fixed_Set(&iStack_2c,0x4000);
      FixedAddAssign(&(local_14->base_VisUnit).base_GameUnit.position.nY,&iStack_2c);
    }
    if ((local_14->dwPhysicsFlags >> 2 & 1) == 0) {
      (**(code **)((int)(local_14->base_VisUnit).base_GameUnit.base_MsgReceiverInterface.pVtable +
                  0x54))(local_14);
    }
    else {
      (**(code **)((int)(local_14->base_VisUnit).base_GameUnit.base_MsgReceiverInterface.pVtable +
                  0x50))(local_14);
    }
    if ((local_14->dwPhysicsFlags >> 5 & 1) != 0) {
      Fixed_Copy(&(local_14->base_VisUnit).base_GameUnit.position.nX,
                 &(local_14->previousPosition).nX);
    }
    if ((local_14->dwPhysicsFlags >> 6 & 1) != 0) {
      Fixed_Copy(&(local_14->base_VisUnit).base_GameUnit.position.nY,
                 &(local_14->previousPosition).nY);
    }
    if ((local_14->dwPhysicsFlags >> 7 & 1) != 0) {
      Fixed_Copy(&(local_14->base_VisUnit).base_GameUnit.position.nZ,
                 &(local_14->previousPosition).nZ);
    }
    if ((local_14->dwPhysicsFlags >> 3 & 1) != 0) {
      if (((((local_14->dwPhysicsFlags >> 6 ^ 1) & 1) != 0) &&
          (bVar1 = PhysicUnit_IsOnGround(local_14), bVar1)) &&
         ((local_14->dwPhysicsFlags >> 4 & 1) != 0)) {
        FixedVec3_CopyCtor(&VStack_28,&(local_14->base_VisUnit).base_GameUnit.position);
        Fixed_Set(&iStack_34,0x4000);
        local_30 = FixedShiftLeft(&iStack_34,1);
        Fixed_SubtractAssign(&VStack_28.nY,&local_30);
        ObjectBounds_CopyCtor
                  (&UStack_50.minimum,&(local_14->base_VisUnit).base_GameUnit.localBounds.minimum);
        Fixed_Set(&iStack_54,0x28f);
        FixedAddAssign((int *)&UStack_50,&iStack_54);
        Fixed_Set(&iStack_58,0x28f);
        FixedAddAssign(&UStack_50.minimum.nZ,&iStack_58);
        Fixed_Set(&iStack_5c,0x28f);
        Fixed_SubtractAssign(&UStack_50.maximum.nX,&iStack_5c);
        Fixed_Set(&iStack_60,0x28f);
        Fixed_SubtractAssign(&UStack_50.maximum.nZ,&iStack_60);
        Bsp_Trace(&BStack_90,local_14->pBsp,&(local_14->base_VisUnit).base_GameUnit.position,
                  &VStack_28,&UStack_50);
        BspTraceResult_Assign(&local_14->movementTrace,&BStack_90);
        if ((local_14->movementTrace).nStartSolid == 1) {
          FixedVec3_Copy(&(local_14->base_VisUnit).base_GameUnit.position.nX,
                         (undefined4 *)&local_14->movementTrace);
        }
      }
      PhysicUnit_CheckGround(local_14);
    }
  }
  VisUnit_Update(local_14);
  local_94 = Bsp_GetLightIntensity(local_14->pBsp,&(local_14->base_VisUnit).base_GameUnit.position);
  Fixed_Set(&iStack_98,0x4ccc);
  Fixed_SubtractAssign(&local_94,&iStack_98);
  Fixed_Copy(&((local_14->base_VisUnit).pPrimaryObject)->nObjectIntensity,&local_94);
  if ((local_14->base_VisUnit).bShadowEnabled != 0) {
    PhysicUnit_UpdateShadow(local_14);
  }
  ObjectBounds_Translate
            ((ObjectBounds *)&UStack_50,
             (ObjectBounds *)&(local_14->base_VisUnit).base_GameUnit.localBounds,
             &(local_14->base_VisUnit).base_GameUnit.position);
  ObjectBounds_Copy((undefined4 *)&(local_14->base_VisUnit).base_GameUnit.collisionBounds,
                    (undefined4 *)&UStack_50);
  ObjectBounds_Translate
            ((ObjectBounds *)&UStack_50,(ObjectBounds *)&local_14->secondaryLocalBounds,
             &(local_14->base_VisUnit).base_GameUnit.position);
  ObjectBounds_Copy((undefined4 *)&local_14->secondaryCollisionBounds,(undefined4 *)&UStack_50);
  return;
}


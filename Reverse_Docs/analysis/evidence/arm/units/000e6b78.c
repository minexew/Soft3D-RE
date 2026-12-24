// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e6b78
// Existing name: PhysicUnit_MoveSlide
// Exact native signature: void __stdcall PhysicUnit_MoveSlide(PhysicUnit * this)
// Body: 0x000e6b78..0x000e74af
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "0003e608", "name": "BspTraceResult_Assign"}, {"address": "00011378", "name": "Bsp_Trace"}, {"address": "000115d0", "name": "FixedAbsValue"}, {"address": "00013af4", "name": "FixedAddAssign"}, {"address": "000114dc", "name": "FixedEqual"}, {"address": "0001151c", "name": "FixedGreater"}, {"address": "00011654", "name": "FixedLessEqual"}, {"address": "00010f6c", "name": "FixedVec3_Add"}, {"address": "00010f08", "name": "FixedVec3_Copy"}, {"address": "000112c4", "name": "FixedVec3_CopyCtor"}, {"address": "00127e84", "name": "FixedVec3_Dot"}, {"address": "00127a04", "name": "FixedVec3_Length"}, {"address": "00127b90", "name": "FixedVec3_Normalize"}, {"address": "00013c7c", "name": "FixedVec3_ScaleAssign"}, {"address": "00081110", "name": "FixedVec3_ScaleValue"}, {"address": "0012ab14", "name": "FixedVec3_Slide"}, {"address": "00013860", "name": "FixedVec3_Zero"}, {"address": "00011750", "name": "FixedVec3_ZeroDuplicate"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "000117d4", "name": "Fixed_SubtractAssign"}, {"address": "0002205c", "name": "ObjectBounds_Copy"}, {"address": "00013b30", "name": "ObjectBounds_Translate"}, {"address": "000e768c", "name": "PhysicUnit_IsVelocityNearlyZero"}, {"address": "0013a21c", "name": "memcpy"}]
// refs: ["0x00008000", "0x00010000", "0x00010d60", "0x00010d98", "0x00010f08", "0x00010f6c", "0x000112c4", "0x00011378", "0x000114dc", "0x0001151c", "0x000115d0", "0x00011654", "0x00011750", "0x000117d4", "0x00013860", "0x00013af4", "0x00013b30", "0x00013c7c", "0x0002205c", "0x0003e608", "0x00081110", "0x000e6ba0", "0x000e6bb8", "0x000e6bc8", "0x000e6e34", "0x000e6f88", "0x000e6fcc", "0x000e7010", "0x000e7058", "0x000e7080", "0x000e70c4", "0x000e7108", "0x000e7154", "0x000e71b4", "0x000e71bc", "0x000e728c", "0x000e72d0", "0x000e7300", "0x000e735c", "0x000e73cc", "0x000e7414", "0x000e7450", "0x000e7498", "0x000e74a8", "0x000e74b0", "0x000e768c", "0x00127a04", "0x00127b90", "0x00127e84", "0x0012ab14", "0x0013a21c", "0x00154948", "0x0015c948<0x000e74b0"]


// Per-axis unit rejection followed by up to five BSP slide iterations with 1.01 projection and
// original-speed restoration.

void PhysicUnit_MoveSlide(PhysicUnit *this)

{
  bool bVar1;
  int iVar2;
  Vec3 *pVVar3;
  bool bVar4;
  int local_140;
  Vec3 *local_13c;
  int iStack_138;
  int local_134;
  int iStack_130;
  int local_12c;
  int local_128;
  int iStack_124;
  int iStack_120;
  undefined4 uStack_11c;
  BspTraceResult BStack_118;
  int local_e8;
  int local_e4;
  undefined4 uStack_e0;
  undefined4 uStack_dc;
  undefined4 uStack_d8;
  undefined4 uStack_d4;
  undefined4 uStack_d0;
  bool local_c9;
  undefined4 uStack_c8;
  undefined4 uStack_c4;
  undefined4 uStack_c0;
  undefined4 uStack_bc;
  ObjectBounds OStack_b8;
  undefined4 uStack_a0;
  undefined4 uStack_9c;
  Vec3 local_98;
  int local_8c;
  Vec3 VStack_88;
  Vec3 VStack_78;
  int local_64;
  Vec3 aVStack_60 [5];
  int local_20;
  PhysicUnit *local_1c;
  
  local_1c = this;
  bVar1 = PhysicUnit_IsVelocityNearlyZero(this);
  if (bVar1) {
    return;
  }
  local_20 = 0;
  local_13c = aVStack_60;
  for (local_140 = 4; local_140 != -1; local_140 = local_140 + -1) {
    FixedVec3_Zero(&local_13c->nX);
    local_13c = local_13c + 1;
  }
  Fixed_Set(&local_64,0x10000);
  FixedVec3_Zero(&VStack_78.nX);
  FixedVec3_CopyCtor(&VStack_88,&local_1c->velocity);
  local_8c = FixedVec3_Length(&local_1c->velocity);
  if (local_1c->pUnitManager != (GameUnitManager *)0x0) {
    memcpy(&local_98,PTR_DAT_000e74b0,3);
    FixedVec3_Copy(&(local_1c->velocity).nX,&VStack_88.nX);
    Fixed_Set(&uStack_9c,0);
    Fixed_Copy(&(local_1c->velocity).nY,&uStack_9c);
    Fixed_Set(&uStack_a0,0);
    Fixed_Copy(&(local_1c->velocity).nZ,&uStack_a0);
    FixedVec3_Copy(&VStack_78.nX,&(local_1c->base_VisUnit).base_GameUnit.position.nX);
    FixedAddAssign(&VStack_78.nX,&(local_1c->velocity).nX);
    ObjectBounds_Translate
              (&OStack_b8,(ObjectBounds *)&(local_1c->base_VisUnit).base_GameUnit.localBounds,
               &VStack_78);
    ObjectBounds_Copy((undefined4 *)&(local_1c->base_VisUnit).base_GameUnit.collisionBounds,
                      (undefined4 *)&OStack_b8);
    (**(code **)((int)(local_1c->base_VisUnit).base_GameUnit.base_MsgReceiverInterface.pVtable +
                0x4c))(local_1c);
    local_98.nX._0_1_ = local_1c->nUnitCollision != 0;
    if ((local_1c->dwPhysicsFlags >> 9 & 1) != 0) {
      FixedVec3_Copy(&(local_1c->velocity).nX,&VStack_88.nX);
      Fixed_Set(&uStack_bc,0);
      Fixed_Copy(&(local_1c->velocity).nX,&uStack_bc);
      Fixed_Set(&uStack_c0,0);
      Fixed_Copy(&(local_1c->velocity).nZ,&uStack_c0);
      FixedVec3_Copy(&VStack_78.nX,&(local_1c->base_VisUnit).base_GameUnit.position.nX);
      FixedAddAssign(&VStack_78.nY,&(local_1c->velocity).nY);
      ObjectBounds_Translate
                (&OStack_b8,(ObjectBounds *)&(local_1c->base_VisUnit).base_GameUnit.localBounds,
                 &VStack_78);
      ObjectBounds_Copy((undefined4 *)&(local_1c->base_VisUnit).base_GameUnit.collisionBounds,
                        (undefined4 *)&OStack_b8);
      (**(code **)((int)(local_1c->base_VisUnit).base_GameUnit.base_MsgReceiverInterface.pVtable +
                  0x4c))(local_1c);
      local_98.nX._1_1_ = local_1c->nUnitCollision != 0;
    }
    FixedVec3_Copy(&(local_1c->velocity).nX,&VStack_88.nX);
    Fixed_Set(&uStack_c4,0);
    Fixed_Copy(&(local_1c->velocity).nY,&uStack_c4);
    Fixed_Set(&uStack_c8,0);
    Fixed_Copy(&(local_1c->velocity).nX,&uStack_c8);
    FixedVec3_Copy(&VStack_78.nX,&(local_1c->base_VisUnit).base_GameUnit.position.nX);
    FixedAddAssign(&VStack_78.nZ,&(local_1c->velocity).nZ);
    ObjectBounds_Translate
              (&OStack_b8,(ObjectBounds *)&(local_1c->base_VisUnit).base_GameUnit.localBounds,
               &VStack_78);
    ObjectBounds_Copy((undefined4 *)&(local_1c->base_VisUnit).base_GameUnit.collisionBounds,
                      (undefined4 *)&OStack_b8);
    (**(code **)((int)(local_1c->base_VisUnit).base_GameUnit.base_MsgReceiverInterface.pVtable +
                0x4c))(local_1c);
    local_98.nX._2_1_ = local_1c->nUnitCollision != 0;
    FixedVec3_Copy(&(local_1c->velocity).nX,&VStack_88.nX);
    local_c9 = false;
    if ((local_1c->dwPhysicsFlags >> 9 & 1) == 0) {
      if (((char)local_98.nX != '\0') && (local_98.nX._2_1_ != '\0')) {
        FixedVec3_ZeroDuplicate(&(local_1c->velocity).nX);
        return;
      }
      bVar1 = (char)local_98.nX != '\0';
      if (bVar1) {
        Fixed_Set(&uStack_dc,0);
        Fixed_Copy(&(local_1c->velocity).nX,&uStack_dc);
        local_1c->aAxisCollision[0] = 1;
      }
      local_c9 = bVar1;
      if (local_98.nX._2_1_ != '\0') {
        Fixed_Set(&uStack_e0,0);
        Fixed_Copy(&(local_1c->velocity).nZ,&uStack_e0);
        local_c9 = true;
        local_1c->aAxisCollision[2] = 1;
      }
    }
    else {
      if ((((char)local_98.nX != '\0') && (local_98.nX._1_1_ != '\0')) &&
         (local_98.nX._2_1_ != '\0')) {
        FixedVec3_ZeroDuplicate(&(local_1c->velocity).nX);
        return;
      }
      bVar1 = (char)local_98.nX != '\0';
      if (bVar1) {
        Fixed_Set(&uStack_d0,0);
        Fixed_Copy(&(local_1c->velocity).nX,&uStack_d0);
        local_1c->aAxisCollision[0] = 1;
      }
      bVar4 = local_98.nX._1_1_ != '\0';
      if (bVar4) {
        local_c9 = bVar1;
        Fixed_Set(&uStack_d4,0);
        Fixed_Copy(&(local_1c->velocity).nY,&uStack_d4);
        local_1c->aAxisCollision[1] = 1;
      }
      local_c9 = bVar4 || bVar1;
      if (local_98.nX._2_1_ != '\0') {
        Fixed_Set(&uStack_d8,0);
        Fixed_Copy(&(local_1c->velocity).nZ,&uStack_d8);
        local_c9 = true;
        local_1c->aAxisCollision[2] = 1;
      }
    }
    if (local_c9 != false) {
      iVar2 = FixedAbsValue((local_1c->velocity).nX);
      if (((iVar2 < 0x65) && (iVar2 = FixedAbsValue((local_1c->velocity).nY), iVar2 < 0x65)) &&
         (iVar2 = FixedAbsValue((local_1c->velocity).nZ), iVar2 < 0x65)) {
        return;
      }
      Fixed_Set(&local_e4,0x640000);
      FixedVec3_ScaleAssign((uint *)&local_1c->velocity,local_e4);
      FixedVec3_Normalize(&local_1c->velocity,&local_1c->velocity);
      FixedVec3_ScaleAssign((uint *)&local_1c->velocity,local_8c);
      FixedVec3_Copy(&VStack_88.nX,&(local_1c->velocity).nX);
    }
  }
  local_e8 = 0;
  while( true ) {
    if (4 < local_e8) {
      return;
    }
    FixedVec3_ScaleValue(&OStack_b8.minimum,local_64,&local_1c->velocity);
    FixedVec3_Add(&local_98,&(local_1c->base_VisUnit).base_GameUnit.position,&OStack_b8.minimum);
    FixedVec3_Copy(&VStack_78.nX,&local_98.nX);
    Bsp_Trace(&BStack_118,local_1c->pBsp,&(local_1c->base_VisUnit).base_GameUnit.position,&VStack_78
              ,&(local_1c->base_VisUnit).base_GameUnit.localBounds);
    BspTraceResult_Assign(&local_1c->movementTrace,&BStack_118);
    if ((local_1c->movementTrace).nAllSolid != 0) {
      Fixed_Set(&uStack_11c,0);
      Fixed_Copy(&(local_1c->velocity).nY,&uStack_11c);
      return;
    }
    Fixed_Set(&iStack_120,0);
    bVar1 = FixedGreater(&(local_1c->movementTrace).fraction,&iStack_120);
    if (bVar1) {
      FixedVec3_Copy(&(local_1c->base_VisUnit).base_GameUnit.position.nX,
                     (undefined4 *)&local_1c->movementTrace);
    }
    Fixed_Set(&iStack_124,0x10000);
    bVar1 = FixedEqual(&(local_1c->movementTrace).fraction,&iStack_124);
    if (bVar1) {
      return;
    }
    Fixed_SubtractAssign(&local_64,&(local_1c->movementTrace).fraction);
    pVVar3 = aVStack_60 + local_20;
    local_20 = local_20 + 1;
    FixedVec3_Copy(&pVVar3->nX,&(local_1c->movementTrace).planeNormal.nX);
    for (local_128 = 0; local_128 < local_20; local_128 = local_128 + 1) {
      local_12c = FixedVec3_Dot(&local_1c->velocity,aVStack_60 + local_128);
      Fixed_Set(&iStack_130,0x1999);
      bVar1 = FixedGreater(&local_12c,&iStack_130);
      if (!bVar1) {
        FixedVec3_Slide(&local_1c->velocity,&local_1c->velocity,aVStack_60 + local_128);
        bVar1 = PhysicUnit_IsVelocityNearlyZero(local_1c);
        if (bVar1) {
          return;
        }
        FixedVec3_Normalize(&local_1c->velocity,&local_1c->velocity);
        FixedVec3_ScaleAssign((uint *)&local_1c->velocity,local_8c);
      }
    }
    local_134 = FixedVec3_Dot(&local_1c->velocity,&VStack_88);
    Fixed_Set(&iStack_138,0);
    bVar1 = FixedLessEqual(&local_134,&iStack_138);
    if (bVar1) break;
    local_e8 = local_e8 + 1;
  }
  return;
}


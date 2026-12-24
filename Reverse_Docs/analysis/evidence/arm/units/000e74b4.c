// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e74b4
// Existing name: PhysicUnit_MoveSimple
// Exact native signature: void __stdcall PhysicUnit_MoveSimple(PhysicUnit * this)
// Body: 0x000e74b4..0x000e75f3
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "0003e608", "name": "BspTraceResult_Assign"}, {"address": "00011378", "name": "Bsp_Trace"}, {"address": "00010f6c", "name": "FixedVec3_Add"}, {"address": "00010f08", "name": "FixedVec3_Copy"}, {"address": "00011750", "name": "FixedVec3_ZeroDuplicate"}, {"address": "0002205c", "name": "ObjectBounds_Copy"}, {"address": "00013b30", "name": "ObjectBounds_Translate"}, {"address": "000e768c", "name": "PhysicUnit_IsVelocityNearlyZero"}]
// refs: ["0x00010f08", "0x00010f6c", "0x00011378", "0x00011750", "0x00013b30", "0x0002205c", "0x0003e608", "0x000e74dc", "0x000e7574", "0x000e75d4", "0x000e768c"]


// Rejects unit overlap, otherwise traces direct movement and zeroes velocity on a solid trace.

void PhysicUnit_MoveSimple(PhysicUnit *this)

{
  bool bVar1;
  BspTraceResult BStack_70;
  ObjectBounds OStack_40;
  Vec3 VStack_28;
  PhysicUnit *local_14;
  
  local_14 = this;
  bVar1 = PhysicUnit_IsVelocityNearlyZero(this);
  if (!bVar1) {
    FixedVec3_Add(&VStack_28,&(local_14->base_VisUnit).base_GameUnit.position,&local_14->velocity);
    if (local_14->pUnitManager != (GameUnitManager *)0x0) {
      ObjectBounds_Translate
                (&OStack_40,(ObjectBounds *)&(local_14->base_VisUnit).base_GameUnit.localBounds,
                 &VStack_28);
      ObjectBounds_Copy((undefined4 *)&(local_14->base_VisUnit).base_GameUnit.collisionBounds,
                        (undefined4 *)&OStack_40);
      (**(code **)((int)(local_14->base_VisUnit).base_GameUnit.base_MsgReceiverInterface.pVtable +
                  0x4c))(local_14);
      if (local_14->nUnitCollision != 0) {
        FixedVec3_ZeroDuplicate(&(local_14->velocity).nX);
        return;
      }
    }
    Bsp_Trace(&BStack_70,local_14->pBsp,&(local_14->base_VisUnit).base_GameUnit.position,&VStack_28,
              &(local_14->base_VisUnit).base_GameUnit.localBounds);
    BspTraceResult_Assign(&local_14->movementTrace,&BStack_70);
    if ((local_14->movementTrace).nStartSolid != 0) {
      FixedVec3_ZeroDuplicate(&(local_14->velocity).nX);
    }
    FixedVec3_Copy(&(local_14->base_VisUnit).base_GameUnit.position.nX,
                   (undefined4 *)&local_14->movementTrace);
  }
  return;
}


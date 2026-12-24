// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00077818
// Existing name: Creature_SnapToGround
// Exact native signature: void __stdcall Creature_SnapToGround(Creature * this)
// Body: 0x00077818..0x000778ef
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0008e084", "name": "BullyDay3_UpdateQte"}, {"address": "00067ba4", "name": "GameSI_TeleportPlayer"}, {"address": "000395dc", "name": "Player_ResetForMap"}, {"address": "00010864", "name": "Worm_UpdateAttack"}]
// callees: [{"address": "0003e608", "name": "BspTraceResult_Assign"}, {"address": "00011378", "name": "Bsp_Trace"}, {"address": "00010f08", "name": "FixedVec3_Copy"}, {"address": "000112c4", "name": "FixedVec3_CopyCtor"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "000117d4", "name": "Fixed_SubtractAssign"}]
// refs: ["0x00010d98", "0x00010f08", "0x000112c4", "0x00011378", "0x000117d4", "0x0003e608", "0x000778d0"]


// Traces 10 units down, snaps on startSolid, and updates previous position.

void Creature_SnapToGround(Creature *this)

{
  BspTraceResult BStack_60;
  int iStack_2c;
  Vec3 VStack_28;
  Creature *local_14;
  
  local_14 = this;
  FixedVec3_CopyCtor(&VStack_28,&(this->base_PhysicUnit).base_VisUnit.base_GameUnit.position);
  Fixed_Set(&iStack_2c,0xa0000);
  Fixed_SubtractAssign(&VStack_28.nY,&iStack_2c);
  Bsp_Trace(&BStack_60,(local_14->base_PhysicUnit).pBsp,
            &(local_14->base_PhysicUnit).base_VisUnit.base_GameUnit.position,&VStack_28,
            &(local_14->base_PhysicUnit).base_VisUnit.base_GameUnit.localBounds);
  BspTraceResult_Assign(&(local_14->base_PhysicUnit).movementTrace,&BStack_60);
  if ((local_14->base_PhysicUnit).movementTrace.nStartSolid == 1) {
    FixedVec3_Copy(&(local_14->base_PhysicUnit).base_VisUnit.base_GameUnit.position.nX,
                   (undefined4 *)&(local_14->base_PhysicUnit).movementTrace);
  }
  FixedVec3_Copy(&(local_14->base_PhysicUnit).previousPosition.nX,
                 &(local_14->base_PhysicUnit).base_VisUnit.base_GameUnit.position.nX);
  return;
}


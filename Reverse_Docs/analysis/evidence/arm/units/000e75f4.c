// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e75f4
// Existing name: PhysicUnit_CheckGround
// Exact native signature: void __stdcall PhysicUnit_CheckGround(PhysicUnit * this)
// Body: 0x000e75f4..0x000e768b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000454a4", "name": "MyGameUnitMgr_AddEnemy"}, {"address": "000e64b8", "name": "PhysicUnit_Update"}]
// callees: [{"address": "0003e608", "name": "BspTraceResult_Assign"}, {"address": "00011378", "name": "Bsp_Trace"}, {"address": "000112c4", "name": "FixedVec3_CopyCtor"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "000117d4", "name": "Fixed_SubtractAssign"}]
// refs: ["0x00008000", "0x00010d98", "0x000112c4", "0x00011378", "0x000117d4", "0x0003e608"]


// Traces 0.5 unit downward using local bounds.

void PhysicUnit_CheckGround(PhysicUnit *this)

{
  BspTraceResult BStack_60;
  int iStack_2c;
  Vec3 VStack_28;
  PhysicUnit *local_14;
  
  local_14 = this;
  FixedVec3_CopyCtor(&VStack_28,&(this->base_VisUnit).base_GameUnit.position);
                    // P12: CheckGround constructs Y=0x8000 and subtracts it from position at
                    // 0xe7630-0xe763c. The 0x140000 constant belongs to shadow tracing, not this
                    // ground query.
  Fixed_Set(&iStack_2c,0x8000);
  Fixed_SubtractAssign(&VStack_28.nY,&iStack_2c);
  Bsp_Trace(&BStack_60,local_14->pBsp,&(local_14->base_VisUnit).base_GameUnit.position,&VStack_28,
            &(local_14->base_VisUnit).base_GameUnit.localBounds);
  BspTraceResult_Assign(&local_14->groundTrace,&BStack_60);
  return;
}


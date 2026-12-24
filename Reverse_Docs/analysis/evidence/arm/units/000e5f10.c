// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e5f10
// Existing name: PhysicUnit_Ctor
// Exact native signature: PhysicUnit * __stdcall PhysicUnit_Ctor(PhysicUnit * this, s3dResManager * resources, int cacheLevel, Renderer * renderer, AudioManager * audio, Bsp * bsp)
// Body: 0x000e5f10..0x000e609f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00076698", "name": "Creature_Ctor"}, {"address": "000db5e0", "name": "Things_Ctor"}, {"address": "000db698", "name": "Things_CtorDuplicate"}]
// callees: [{"address": "000812e8", "name": "BspTraceResult_Ctor"}, {"address": "000a76dc", "name": "FillMemory"}, {"address": "00010ff0", "name": "FixedVec3_Set"}, {"address": "00013860", "name": "FixedVec3_Zero"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "00013c44", "name": "ObjectBounds_Zero"}, {"address": "000d8c88", "name": "VisUnit_Ctor"}]
// refs: ["0x00008000", "0x00010d98", "0x00010ff0", "0x00013860", "0x00013c44", "0x000812e8", "0x000a76dc", "0x000d8c88", "0x000e60a0", "0x000e7b5c<0x0015c958", "0x00154958", "0x0015c958<0x000e60a0"]


// Sets flags 0xf, friction 0.5, zero velocity, empty traces, and unit type 2.

PhysicUnit *
PhysicUnit_Ctor(PhysicUnit *this,s3dResManager *resources,int cacheLevel,Renderer *renderer,
               AudioManager *audio,Bsp *bsp)

{
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  Renderer *local_28;
  int local_24;
  s3dResManager *local_20;
  PhysicUnit *local_1c;
  
  local_28 = renderer;
  local_24 = cacheLevel;
  local_20 = resources;
  local_1c = this;
  VisUnit_Ctor(&this->base_VisUnit,resources,cacheLevel,renderer,audio);
  (local_1c->base_VisUnit).base_GameUnit.base_MsgReceiverInterface.pVtable =
       PTR_vtable_PhysicUnit_functions_000e60a0;
  local_1c->dwPhysicsFlags = 0xf;
  FixedVec3_Zero(&(local_1c->previousPosition).nX);
  Fixed_Set(&local_2c,0);
  Fixed_Set(&local_30,0);
  Fixed_Set(&local_34,0);
  FixedVec3_Set(&(local_1c->velocity).nX,local_2c,local_30,local_34);
  local_1c->nYawVelocity = 0;
  Fixed_Set(&local_1c->friction,0x8000);
  ObjectBounds_Zero((undefined4 *)&local_1c->secondaryLocalBounds);
  ObjectBounds_Zero((undefined4 *)&local_1c->secondaryCollisionBounds);
  BspTraceResult_Ctor((undefined4 *)&local_1c->movementTrace);
  local_1c->pBsp = bsp;
  local_1c->pUnitManager = (GameUnitManager *)0x0;
  BspTraceResult_Ctor((undefined4 *)&local_1c->groundTrace);
  FillMemory(&local_1c->secondaryLocalBounds,0,0x18);
  FillMemory(&local_1c->groundTrace,0,0x30);
  (local_1c->unitQueryResult).nCount = 0;
  (local_1c->base_VisUnit).base_GameUnit.nUnitType = 2;
  (local_1c->movementTrace).nStartSolid = 0;
  return local_1c;
}


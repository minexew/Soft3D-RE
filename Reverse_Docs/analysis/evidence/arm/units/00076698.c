// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00076698
// Existing name: Creature_Ctor
// Exact native signature: Creature * __stdcall Creature_Ctor(Creature * this, s3dResManager * resources, int cacheLevel, Renderer * renderer, AudioManager * audio, Bsp * bsp)
// Body: 0x00076698..0x000767cf
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000723a0", "name": "Enemy_Ctor"}, {"address": "0003867c", "name": "Player_Ctor"}, {"address": "00038234", "name": "Player_CtorDuplicate"}]
// callees: [{"address": "00077b8c", "name": "CreatureState_Init"}, {"address": "00010ff0", "name": "FixedVec3_Set"}, {"address": "00013860", "name": "FixedVec3_Zero"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "000e5f10", "name": "PhysicUnit_Ctor"}]
// refs: ["0x000000da<0x00139e60", "0x00008000", "0x00010d98", "0x00010ff0", "0x00013860", "0x000767d0", "0x00076964<0x00141e60", "0x00077b8c", "0x000e5f10", "0x00139e60", "0x00141e60<0x000767d0"]


// Initializes navigation history, speed 0.5, path links, hearing state, and unit type 6.

Creature *
Creature_Ctor(Creature *this,s3dResManager *resources,int cacheLevel,Renderer *renderer,
             AudioManager *audio,Bsp *bsp)

{
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  Renderer *local_20;
  int local_1c;
  s3dResManager *local_18;
  Creature *local_14;
  
  local_20 = renderer;
  local_1c = cacheLevel;
  local_18 = resources;
  local_14 = this;
  PhysicUnit_Ctor(&this->base_PhysicUnit,resources,cacheLevel,renderer,(AudioManager *)bsp,
                  (Bsp *)audio);
  (local_14->base_PhysicUnit).base_VisUnit.base_GameUnit.base_MsgReceiverInterface.pVtable =
       PTR_vtable_Creature_functions_000767d0;
  CreatureState_Init(local_14->aHistory);
  Fixed_Set(&local_14->navigationSpeed,0x8000);
  local_14->pPreviousPathNode = (BspPathNode *)0x0;
  local_14->pCurrentPathNode = (BspPathNode *)0x0;
  local_14->nReachedCurrentPathNode = 0;
  local_14->nNavigationEnabled = 0;
  local_14->nUnknown6c8 = 0;
  local_14->nDestinationReached = 0;
  FixedVec3_Zero(&(local_14->navigationTarget).nX);
  Fixed_Set(&local_24,0);
  Fixed_Set(&local_28,0);
  Fixed_Set(&local_2c,0);
  FixedVec3_Set(&(local_14->lastHeardPosition).nX,local_24,local_28,local_2c);
  (local_14->base_PhysicUnit).base_VisUnit.base_GameUnit.nUnitType = 6;
  return local_14;
}


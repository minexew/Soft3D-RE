// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000d9374
// Existing name: VisUnit_LoadObjects
// Exact native signature: int __stdcall VisUnit_LoadObjects(VisUnit * this, wchar16 * name, wchar16 * directory, int count)
// Body: 0x000d9374..0x000d94b7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0008c37c", "name": "BullyDay3_Spawn"}, {"address": "000236e8", "name": "BullyDay5_LoadResources"}, {"address": "00072bd8", "name": "Enemy_LoadResources"}, {"address": "00044b74", "name": "MyGameUnitMgr_AddThing"}, {"address": "0003ad28", "name": "Player_LoadAdultModel"}, {"address": "0003aaa4", "name": "Player_LoadYoungModel"}, {"address": "0002bd6c", "name": "Scene_CreatePlayer"}, {"address": "0002d100", "name": "Scene_Update"}, {"address": "00025eac", "name": "VisUnit_LoadState"}]
// callees: [{"address": "0002205c", "name": "ObjectBounds_Copy"}, {"address": "000edcb0", "name": "ObjectGroup_Ctor"}, {"address": "00010ec8", "name": "ObjectGroup_GetObject"}, {"address": "000edd70", "name": "ObjectGroup_Load"}, {"address": "000da418", "name": "VisUnit_SetCacheLevel"}, {"address": "0013a2d4", "name": "operator_new"}]
// refs: ["0x00010ec8", "0x0002205c", "0x000d93fc", "0x000d941c", "0x000d9468", "0x000da418", "0x000edcb0", "0x000edd70", "0x0013a2d4", "0xffffffd8"]


// Load object group. Allocate only when group null; ObjectGroup_Load clears old objects without
// clearing current LOD/depth. On success localBounds and primary pointer come from object zero.
// Portable vectors/guards replace fixed-allocation invalid access.

int VisUnit_LoadObjects(VisUnit *this,wchar16 *name,wchar16 *directory,int count)

{
  ObjectGroup *this_00;
  Object *pOVar1;
  int local_30;
  
  if (this->pObjectGroup == (ObjectGroup *)0x0) {
    this_00 = operator_new(0x14);
    if (this_00 != (ObjectGroup *)0x0) {
      ObjectGroup_Ctor(this_00);
    }
    this->pObjectGroup = this_00;
    VisUnit_SetCacheLevel((int)this->pObjectGroup,this->pRenderer);
  }
  local_30 = ObjectGroup_Load(this->pObjectGroup,this->pResourceManager,this->nCacheLevel,name,
                              directory,count);
  if (local_30 == 0) {
    pOVar1 = ObjectGroup_GetObject(this->pObjectGroup,0);
    ObjectBounds_Copy((undefined4 *)&(this->base_GameUnit).localBounds,
                      (undefined4 *)&pOVar1->primaryBounds);
    pOVar1 = ObjectGroup_GetObject(this->pObjectGroup,0);
    this->pPrimaryObject = pOVar1;
    local_30 = 0;
  }
  return local_30;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000f0274
// Existing name: GameUnitManager_UpdateUnits
// Exact native signature: void __stdcall GameUnitManager_UpdateUnits(GameUnitManager * this)
// Body: 0x000f0274..0x000f0317
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0004519c", "name": "MyGameUnitMgr_Update"}]
// callees: []
// refs: ["0x000f0290", "0x000f02c0", "0x000f0300", "0x000f0310"]


// Updates every unit in all eight buckets, saving next before virtual dispatch.

void GameUnitManager_UpdateUnits(GameUnitManager *this)

{
  GameUnit *pGVar1;
  int local_20;
  GameUnit *local_18;
  
  for (local_20 = 0; local_20 < 8; local_20 = local_20 + 1) {
    local_18 = this->aBuckets[local_20].pFirst;
    while (local_18 != (GameUnit *)0x0) {
      pGVar1 = local_18->pNextUnit;
      (**(code **)((int)(local_18->base_MsgReceiverInterface).pVtable + 0x20))(local_18);
      local_18 = pGVar1;
    }
  }
  return;
}


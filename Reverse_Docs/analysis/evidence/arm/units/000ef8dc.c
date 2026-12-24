// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000ef8dc
// Existing name: GameUnitManager_ResetBuckets
// Exact native signature: void __stdcall GameUnitManager_ResetBuckets(GameUnitManager * this)
// Body: 0x000ef8dc..0x000ef95b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000ef53c", "name": "GameUnitManager_Ctor"}, {"address": "000ef6d0", "name": "GameUnitManager_CtorDuplicate"}, {"address": "00043b40", "name": "MyGameUnitMgr_Reset"}]
// callees: []
// refs: ["0x000ef8f8", "0x000ef954"]


// Zeros all eight counts and heads without deleting units.

void GameUnitManager_ResetBuckets(GameUnitManager *this)

{
  uint local_18;
  
  for (local_18 = 0; local_18 < 8; local_18 = local_18 + 1) {
    this->aBuckets[local_18].nCount = 0;
    this->aBuckets[local_18].pFirst = (GameUnit *)0x0;
  }
  return;
}


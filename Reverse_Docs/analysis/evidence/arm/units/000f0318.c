// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000f0318
// Existing name: GameUnitManager_PostUpdateUnits
// Exact native signature: void __stdcall GameUnitManager_PostUpdateUnits(GameUnitManager * this)
// Body: 0x000f0318..0x000f03b3
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: []
// refs: ["0x000f0334", "0x000f0364", "0x000f039c", "0x000f03ac"]


// Post-updates every unit in all eight buckets.

void GameUnitManager_PostUpdateUnits(GameUnitManager *this)

{
  GameUnit *local_20;
  int local_18;
  
  for (local_18 = 0; local_18 < 8; local_18 = local_18 + 1) {
    for (local_20 = this->aBuckets[local_18].pFirst; local_20 != (GameUnit *)0x0;
        local_20 = local_20->pNextUnit) {
      (**(code **)((int)(local_20->base_MsgReceiverInterface).pVtable + 0x24))(local_20);
    }
  }
  return;
}


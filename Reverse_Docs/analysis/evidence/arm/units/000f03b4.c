// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000f03b4
// Existing name: GameUnitManager_SubmitUnits
// Exact native signature: void __stdcall GameUnitManager_SubmitUnits(GameUnitManager * this, RenderQueues * queues)
// Body: 0x000f03b4..0x000f0467
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00045414", "name": "MyGameUnitMgr_SubmitRenderables"}]
// callees: []
// refs: ["0x000f03d4", "0x000f0404", "0x000f0440", "0x000f0450", "0x000f0460"]


// Submits only units whose visible field is nonzero.

void GameUnitManager_SubmitUnits(GameUnitManager *this,RenderQueues *queues)

{
  GameUnit *local_24;
  int local_1c;
  
  for (local_1c = 0; local_1c < 8; local_1c = local_1c + 1) {
    for (local_24 = this->aBuckets[local_1c].pFirst; local_24 != (GameUnit *)0x0;
        local_24 = local_24->pNextUnit) {
      if (local_24->nVisible != 0) {
        (**(code **)((int)(local_24->base_MsgReceiverInterface).pVtable + 0x1c))(local_24,queues);
      }
    }
  }
  return;
}


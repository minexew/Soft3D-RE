// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000efb90
// Existing name: GameUnitManager_ClearBucket
// Exact native signature: void __stdcall GameUnitManager_ClearBucket(GameUnitManager * this, int bucket, char destroy)
// Body: 0x000efb90..0x000efc5f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00043b40", "name": "MyGameUnitMgr_Reset"}]
// callees: []
// refs: ["0x000efbe0", "0x000efc2c", "0x000efc34", "0x000efc40"]


// Clears one bucket; optional deletion walks the old linked list.

void GameUnitManager_ClearBucket(GameUnitManager *this,int bucket,char destroy)

{
  GameUnit *pGVar1;
  GameUnit *local_24;
  
  if (destroy != '\0') {
    local_24 = this->aBuckets[bucket].pFirst;
    while (local_24 != (GameUnit *)0x0) {
      pGVar1 = local_24->pNextUnit;
      if ((local_24 != (GameUnit *)0x0) && (local_24 != (GameUnit *)0x0)) {
        (**(code **)((int)(local_24->base_MsgReceiverInterface).pVtable + 4))(local_24);
      }
      local_24 = pGVar1;
    }
  }
  this->aBuckets[bucket].nCount = 0;
  this->aBuckets[bucket].pFirst = (GameUnit *)0x0;
  return;
}


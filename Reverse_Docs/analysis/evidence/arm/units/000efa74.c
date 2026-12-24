// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000efa74
// Existing name: GameUnitManager_RemoveUnitById
// Exact native signature: void __stdcall GameUnitManager_RemoveUnitById(GameUnitManager * this, int id, int bucket, char destroy)
// Body: 0x000efa74..0x000efb8f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0006be7c", "name": "GameSI_RemoveCollisionUnit"}, {"address": "0006a248", "name": "GameSI_RemoveInteractionTrigger"}, {"address": "0006d0dc", "name": "GameSI_RemoveThing"}, {"address": "0006c03c", "name": "GameSI_RemoveTrap"}, {"address": "00017b04", "name": "Lord_UpdateEncounter"}]
// callees: []
// refs: ["0x000efac0", "0x000efb00", "0x000efb10", "0x000efb64", "0x000efb70", "0x000efb88"]


// Remove first matching ID. Same native behavior as identity removal, including retained
// removed-unit next link and unsigned-byte destroy flag.

void GameUnitManager_RemoveUnitById(GameUnitManager *this,int id,int bucket,char destroy)

{
  GameUnit *local_2c;
  GameUnit *local_28;
  
  local_28 = (GameUnit *)0x0;
  local_2c = this->aBuckets[bucket].pFirst;
  while( true ) {
    if (local_2c == (GameUnit *)0x0) {
      return;
    }
    if (local_2c->nUnitId == id) break;
    local_28 = local_2c;
    local_2c = local_2c->pNextUnit;
  }
  if (local_28 == (GameUnit *)0x0) {
    this->aBuckets[bucket].pFirst = local_2c->pNextUnit;
  }
  else {
    local_28->pNextUnit = local_2c->pNextUnit;
  }
                    // Same retained-next behavior for ID removal; only bucket links/count change
                    // before optional destruction.
  this->aBuckets[bucket].nCount = this->aBuckets[bucket].nCount + -1;
  if (destroy == '\0') {
    return;
  }
  if (local_2c == (GameUnit *)0x0) {
    return;
  }
  if (local_2c == (GameUnit *)0x0) {
    return;
  }
  (**(code **)((int)(local_2c->base_MsgReceiverInterface).pVtable + 4))(local_2c);
  return;
}


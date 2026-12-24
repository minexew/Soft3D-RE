// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000ef95c
// Existing name: GameUnitManager_RemoveUnit
// Exact native signature: void __stdcall GameUnitManager_RemoveUnit(GameUnitManager * this, GameUnit * unit, int bucket, char destroy)
// Body: 0x000ef95c..0x000efa73
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00045c6c", "name": "MyGameUnitMgr_RemoveEnemy"}, {"address": "0003f3a4", "name": "PickTrigger_TryPickUp"}, {"address": "000dbc18", "name": "Things_Update"}]
// callees: []
// refs: ["0x000ef9a8", "0x000ef9e4", "0x000ef9f4", "0x000efa48", "0x000efa54", "0x000efa6c"]


// Remove by identity. Relink predecessor/head, decrement bucket count, optionally deleting-destroy.
// No store clears removed unit+0x48; nondeleting removal retains the stale next link.

void GameUnitManager_RemoveUnit(GameUnitManager *this,GameUnit *unit,int bucket,char destroy)

{
  GameUnit *local_2c;
  GameUnit *local_28;
  
  local_28 = (GameUnit *)0x0;
  local_2c = this->aBuckets[bucket].pFirst;
  while( true ) {
    if (local_2c == (GameUnit *)0x0) {
      return;
    }
    if (local_2c == unit) break;
    local_28 = local_2c;
    local_2c = local_2c->pNextUnit;
  }
  if (local_28 == (GameUnit *)0x0) {
    this->aBuckets[bucket].pFirst = local_2c->pNextUnit;
  }
  else {
    local_28->pNextUnit = local_2c->pNextUnit;
  }
                    // Native has no removed+0x48 clear after unlinking. Keep the stale next pointer
                    // for nondeleting reuse.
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


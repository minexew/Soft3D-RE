// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00049860
// Existing name: GameUnitManager_AddUnit
// Exact native signature: void __stdcall GameUnitManager_AddUnit(GameUnitManager * this, GameUnit * unit, int bucket)
// Body: 0x00049860..0x000498cb
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0004460c", "name": "MyGameUnitMgr_AddActTrigger"}, {"address": "00044a00", "name": "MyGameUnitMgr_AddCollisionUnit"}, {"address": "000444bc", "name": "MyGameUnitMgr_AddDoorTrigger"}, {"address": "000454a4", "name": "MyGameUnitMgr_AddEnemy"}, {"address": "000442bc", "name": "MyGameUnitMgr_AddEventTrigger"}, {"address": "00044708", "name": "MyGameUnitMgr_AddHideTrigger"}, {"address": "00044820", "name": "MyGameUnitMgr_AddItemTrigger"}, {"address": "000443a8", "name": "MyGameUnitMgr_AddPickTrigger"}, {"address": "000448e8", "name": "MyGameUnitMgr_AddTalkTrigger"}, {"address": "00044b74", "name": "MyGameUnitMgr_AddThing"}, {"address": "00044aa8", "name": "MyGameUnitMgr_AddTrap"}, {"address": "00043ed8", "name": "MyGameUnitMgr_EntityFactory"}, {"address": "00048314", "name": "MyGameUnitMgr_LoadUnitState"}]
// callees: []
// refs: []


// P18 verified head insertion: unit+0x48=bucket.first at 0x49894-0x498a0, then bucket.first=unit at
// 0x498a4-0x498ac, and count increments. Immediate native load therefore reverses serialized bucket
// order; portable reverse deferred insertion is an explicit completion difference.

void GameUnitManager_AddUnit(GameUnitManager *this,GameUnit *unit,int bucket)

{
  unit->pNextUnit = this->aBuckets[bucket].pFirst;
  this->aBuckets[bucket].pFirst = unit;
  this->aBuckets[bucket].nCount = this->aBuckets[bucket].nCount + 1;
  return;
}


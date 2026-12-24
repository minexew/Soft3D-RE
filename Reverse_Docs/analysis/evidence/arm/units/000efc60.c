// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000efc60
// Existing name: GameUnitManager_QueryPoint
// Exact native signature: UnitQueryResult * __stdcall GameUnitManager_QueryPoint(GameUnitManager * this, Vec3 * point, int bucket, GameUnit * excluded)
// Body: 0x000efc60..0x000efe63
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: []
// refs: ["0x000efca0", "0x000efcd0", "0x000efd00", "0x000efd64", "0x000efd74", "0x000efd84", "0x000efd94", "0x000efdb8", "0x000efdd8", "0x000efe3c", "0x000efe4c"]


// Point query. Bucket -1 visits buckets 0..2, excludes invisible units and the excluded pointer; a
// specific bucket has no visibility gate. Native result writer has no 64-entry bound; portable cap
// is a safety difference.

UnitQueryResult *
GameUnitManager_QueryPoint(GameUnitManager *this,Vec3 *point,int bucket,GameUnit *excluded)

{
  GameUnit *pGVar1;
  int iVar2;
  UnitQueryResult *local_34;
  GameUnit *local_2c;
  int local_24;
  
  (this->queryResult).nCount = 0;
  if (bucket == -1) {
    for (local_24 = 0; local_24 < 3; local_24 = local_24 + 1) {
      for (local_2c = this->aBuckets[local_24].pFirst; local_2c != (GameUnit *)0x0;
          local_2c = local_2c->pNextUnit) {
        if (((local_2c != excluded) && (local_2c->nVisible != 0)) &&
           (pGVar1 = (GameUnit *)
                     (**(code **)((int)(local_2c->base_MsgReceiverInterface).pVtable + 0x10))
                               (local_2c,point), pGVar1 != (GameUnit *)0x0)) {
          iVar2 = (this->queryResult).nCount;
          (this->queryResult).aUnits[iVar2] = pGVar1;
          (this->queryResult).nCount = iVar2 + 1;
        }
      }
    }
  }
  else {
    for (local_2c = this->aBuckets[bucket].pFirst; local_2c != (GameUnit *)0x0;
        local_2c = local_2c->pNextUnit) {
      if ((local_2c != excluded) &&
         (pGVar1 = (GameUnit *)
                   (**(code **)((int)(local_2c->base_MsgReceiverInterface).pVtable + 0x10))
                             (local_2c,point), pGVar1 != (GameUnit *)0x0)) {
        iVar2 = (this->queryResult).nCount;
        (this->queryResult).aUnits[iVar2] = pGVar1;
        (this->queryResult).nCount = iVar2 + 1;
      }
    }
  }
  local_34 = &this->queryResult;
  return local_34;
}


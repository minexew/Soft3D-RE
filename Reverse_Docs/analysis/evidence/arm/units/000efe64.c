// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000efe64
// Existing name: GameUnitManager_QuerySegment
// Exact native signature: UnitQueryResult * __stdcall GameUnitManager_QuerySegment(GameUnitManager * this, Vec3 * start, Vec3 * end, int bucket, GameUnit * excluded)
// Body: 0x000efe64..0x000f006f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: []
// refs: ["0x000efea4", "0x000efed4", "0x000eff04", "0x000eff6c", "0x000eff7c", "0x000eff8c", "0x000eff9c", "0x000effc0", "0x000effe0", "0x000f0048", "0x000f0058"]


// Segment query. Same bucket/visibility/exclusion rules as point query. Native result count and
// pointer array are unchecked; portable caps at 64.

UnitQueryResult *
GameUnitManager_QuerySegment
          (GameUnitManager *this,Vec3 *start,Vec3 *end,int bucket,GameUnit *excluded)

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
                     (**(code **)((int)(local_2c->base_MsgReceiverInterface).pVtable + 0x14))
                               (local_2c,start,end), pGVar1 != (GameUnit *)0x0)) {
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
                   (**(code **)((int)(local_2c->base_MsgReceiverInterface).pVtable + 0x14))
                             (local_2c,start,end), pGVar1 != (GameUnit *)0x0)) {
        iVar2 = (this->queryResult).nCount;
        (this->queryResult).aUnits[iVar2] = pGVar1;
        (this->queryResult).nCount = iVar2 + 1;
      }
    }
  }
  local_34 = &this->queryResult;
  return local_34;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000f0070
// Existing name: GameUnitManager_QueryBounds
// Exact native signature: UnitQueryResult * __stdcall GameUnitManager_QueryBounds(GameUnitManager * this, UnitBounds * bounds, int bucket, GameUnit * excluded)
// Body: 0x000f0070..0x000f0273
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000257c4", "name": "BullyDay5_UpdateThrownSaw"}, {"address": "000e77b4", "name": "PhysicUnit_QueryUnitCollision"}, {"address": "0003315c", "name": "PlayerStateSet_CRun_Update"}, {"address": "000102d8", "name": "Worm_Update"}]
// callees: []
// refs: ["0x000f00b0", "0x000f00e0", "0x000f0110", "0x000f0174", "0x000f0184", "0x000f0194", "0x000f01a4", "0x000f01c8", "0x000f01e8", "0x000f024c", "0x000f025c"]


// Bounds query. Bucket -1 DOES check visible at 0x000f00fc-0x000f010c, exactly like point/segment;
// only the specific-bucket path omits that check. Earlier documentation claiming no visibility test
// was wrong.

UnitQueryResult *
GameUnitManager_QueryBounds(GameUnitManager *this,UnitBounds *bounds,int bucket,GameUnit *excluded)

{
  GameUnit *pGVar1;
  int iVar2;
  UnitQueryResult *local_30;
  GameUnit *local_28;
  int local_20;
  
  (this->queryResult).nCount = 0;
  if (bucket == -1) {
    for (local_20 = 0; local_20 < 3; local_20 = local_20 + 1) {
      for (local_28 = this->aBuckets[local_20].pFirst; local_28 != (GameUnit *)0x0;
          local_28 = local_28->pNextUnit) {
                    // Bounds bucket -1 loads unit+0x4c and skips when zero: visibility is required
                    // here too.
        if (((local_28 != excluded) && (local_28->nVisible != 0)) &&
           (pGVar1 = (GameUnit *)
                     (**(code **)((int)(local_28->base_MsgReceiverInterface).pVtable + 0x18))
                               (local_28,bounds), pGVar1 != (GameUnit *)0x0)) {
          iVar2 = (this->queryResult).nCount;
          (this->queryResult).aUnits[iVar2] = pGVar1;
          (this->queryResult).nCount = iVar2 + 1;
        }
      }
    }
  }
  else {
    for (local_28 = this->aBuckets[bucket].pFirst; local_28 != (GameUnit *)0x0;
        local_28 = local_28->pNextUnit) {
      if ((local_28 != excluded) &&
         (pGVar1 = (GameUnit *)
                   (**(code **)((int)(local_28->base_MsgReceiverInterface).pVtable + 0x18))
                             (local_28,bounds), pGVar1 != (GameUnit *)0x0)) {
        iVar2 = (this->queryResult).nCount;
        (this->queryResult).aUnits[iVar2] = pGVar1;
        (this->queryResult).nCount = iVar2 + 1;
      }
    }
  }
  local_30 = &this->queryResult;
  return local_30;
}


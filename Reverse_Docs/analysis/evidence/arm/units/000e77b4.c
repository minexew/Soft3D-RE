// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e77b4
// Existing name: PhysicUnit_QueryUnitCollision
// Exact native signature: void __stdcall PhysicUnit_QueryUnitCollision(PhysicUnit * this)
// Body: 0x000e77b4..0x000e7847
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0008c2bc", "name": "BullyDay3_QueryUnitCollision"}, {"address": "00023ccc", "name": "BullyDay5_QueryUnitCollision"}, {"address": "0001fd5c", "name": "DarkKen_QueryUnitCollision"}, {"address": "000736bc", "name": "Enemy_QueryUnitCollision"}, {"address": "000123a4", "name": "Victor_QueryUnitCollision"}]
// callees: [{"address": "000f0070", "name": "GameUnitManager_QueryBounds"}, {"address": "00011278", "name": "ObjectBounds_CopyCtor"}, {"address": "0013a21c", "name": "memcpy"}]
// refs: ["0x00011278", "0x000f0070", "0x0013a21c"]


// Calls GameUnitManager_QueryBounds with collisionBounds at +0x30, bucket -1, and excluded=this.
// Copies the result count plus 64-entry pointer record and sets unitCollision from count > 0. This
// is a bounds query, not a point query.

void PhysicUnit_QueryUnitCollision(PhysicUnit *this)

{
  UnitQueryResult *rhs;
  UnitBounds UStack_38;
  PhysicUnit *local_1c;
  
  local_1c = this;
  ObjectBounds_CopyCtor
            (&UStack_38.minimum,&(this->base_VisUnit).base_GameUnit.collisionBounds.minimum);
  rhs = GameUnitManager_QueryBounds(local_1c->pUnitManager,&UStack_38,-1,(GameUnit *)local_1c);
  memcpy(&this->unitQueryResult,rhs,0x104);
  local_1c->nUnitCollision = (uint)(0 < (local_1c->unitQueryResult).nCount);
  return;
}


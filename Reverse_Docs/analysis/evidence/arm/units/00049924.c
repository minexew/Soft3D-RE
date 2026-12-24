// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00049924
// Existing name: GameUnit_CtorDuplicate
// Exact native signature: GameUnit * __stdcall GameUnit_CtorDuplicate(GameUnit * this)
// Body: 0x00049924..0x000499bb
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00044a00", "name": "MyGameUnitMgr_AddCollisionUnit"}, {"address": "00048314", "name": "MyGameUnitMgr_LoadUnitState"}]
// callees: [{"address": "00013860", "name": "FixedVec3_Zero"}, {"address": "00026c40", "name": "MsgReceiverInterface_Ctor"}, {"address": "00013c44", "name": "ObjectBounds_Zero"}]
// refs: ["0x00013860", "0x00013c44", "0x00026c40", "0x00026e10<0x0013c680", "0x000499bc", "0x0013c680<0x000499bc"]


GameUnit * GameUnit_CtorDuplicate(GameUnit *this)

{
  MsgReceiverInterface_Ctor(&this->base_MsgReceiverInterface);
  (this->base_MsgReceiverInterface).pVtable = PTR_vtable_GameUnit_functions_000499bc;
  this->nUnitType = 0;
  this->nUnitId = -1;
  FixedVec3_Zero(&(this->position).nX);
  ObjectBounds_Zero((undefined4 *)&this->localBounds);
  ObjectBounds_Zero((undefined4 *)&this->collisionBounds);
  this->pNextUnit = (GameUnit *)0x0;
  this->nVisible = 1;
  this->nCollisionEnabled = 1;
  return this;
}


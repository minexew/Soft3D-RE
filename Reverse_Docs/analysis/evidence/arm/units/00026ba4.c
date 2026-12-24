// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00026ba4
// Existing name: GameUnit_Ctor
// Exact native signature: GameUnit * __stdcall GameUnit_Ctor(GameUnit * this)
// Body: 0x00026ba4..0x00026c3b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0008ace4", "name": "ActTrigger_Ctor"}, {"address": "0008ac24", "name": "ActTrigger_CtorDuplicate"}, {"address": "000529d0", "name": "BspUnit_Ctor"}, {"address": "00077ef8", "name": "CameraTrigger_Ctor"}, {"address": "00077da8", "name": "CameraTrigger_CtorDuplicate"}, {"address": "00075ea0", "name": "DoorTrigger_Ctor"}, {"address": "00075df8", "name": "DoorTrigger_CtorDuplicate"}, {"address": "00071d54", "name": "EventTrigger_Ctor"}, {"address": "00071cd0", "name": "EventTrigger_CtorDuplicate"}, {"address": "00054984", "name": "HideTrigger_Ctor"}, {"address": "0005488c", "name": "HideTrigger_CtorDuplicate"}, {"address": "0008f098", "name": "ItemTrigger_Ctor"}, {"address": "0008eff4", "name": "ItemTrigger_CtorDuplicate"}, {"address": "00052ba0", "name": "LightTrigger_Ctor"}, {"address": "00052b40", "name": "LightTrigger_CtorDuplicate"}, {"address": "0003eea4", "name": "PickTrigger_Ctor"}, {"address": "00029078", "name": "StayBox_Ctor"}, {"address": "00027420", "name": "Sword_Ctor"}, {"address": "00027228", "name": "Sword_CtorAlt"}, {"address": "0009396c", "name": "TalkTrigger_Ctor"}, {"address": "00093848", "name": "TalkTrigger_CtorDuplicate"}, {"address": "00026a20", "name": "Trap_Ctor"}, {"address": "000269c0", "name": "Trap_CtorDuplicate"}, {"address": "000d8c88", "name": "VisUnit_Ctor"}, {"address": "000d8d90", "name": "VisUnit_CtorDuplicate"}]
// callees: [{"address": "00013860", "name": "FixedVec3_Zero"}, {"address": "00026c40", "name": "MsgReceiverInterface_Ctor"}, {"address": "00013c44", "name": "ObjectBounds_Zero"}]
// refs: ["0x00013860", "0x00013c44", "0x00026c3c", "0x00026c40", "0x00026e10<0x0013c680", "0x0013c680<0x00026c3c"]


// Type 0, id -1, zero position/bounds, no bucket link, visible and collision enabled.

GameUnit * GameUnit_Ctor(GameUnit *this)

{
  MsgReceiverInterface_Ctor(&this->base_MsgReceiverInterface);
  (this->base_MsgReceiverInterface).pVtable = PTR_vtable_GameUnit_functions_00026c3c;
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


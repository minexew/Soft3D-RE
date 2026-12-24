// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000267a0
// Existing name: GameUnit_SaveState
// Exact native signature: void __stdcall GameUnit_SaveState(GameUnit * this, OutputStream * stream)
// Body: 0x000267a0..0x0002682b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0008b35c", "name": "ActTrigger_SaveState"}, {"address": "00078940", "name": "CameraTrigger_SaveState"}, {"address": "00076518", "name": "DoorTrigger_SaveState"}, {"address": "00071f34", "name": "EventTrigger_SaveState"}, {"address": "00054e98", "name": "HideTrigger_SaveState"}, {"address": "0008f284", "name": "ItemTrigger_SaveState"}, {"address": "00052fb0", "name": "LightTrigger_SaveState"}, {"address": "0003f440", "name": "PickTrigger_SaveState"}, {"address": "000299c4", "name": "StayBox_SaveState"}, {"address": "000948c0", "name": "TalkTrigger_SaveState"}, {"address": "00026b24", "name": "Trap_SaveState"}, {"address": "000263b8", "name": "VisUnit_SaveState"}]
// callees: [{"address": "001195d0", "name": "OutputStream_WriteBoundsBE"}, {"address": "00118fcc", "name": "OutputStream_WriteInt32BE"}, {"address": "00119400", "name": "OutputStream_WriteVec3BE"}]
// refs: ["0x00118fcc", "0x00119400", "0x001195d0"]


// Serialize unit type, id, visibility, position, local bounds, and collision bounds as big-endian
// words. Collision-enabled is not serialized.

void GameUnit_SaveState(GameUnit *this,OutputStream *stream)

{
  OutputStream_WriteInt32BE(stream,this->nUnitType);
  OutputStream_WriteInt32BE(stream,this->nUnitId);
  OutputStream_WriteInt32BE(stream,this->nVisible);
  OutputStream_WriteVec3BE(stream,&this->position);
  OutputStream_WriteBoundsBE(stream,(ObjectBounds *)&this->localBounds);
  OutputStream_WriteBoundsBE(stream,(ObjectBounds *)&this->collisionBounds);
  return;
}


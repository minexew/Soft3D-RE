// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00026334
// Existing name: GameUnit_LoadState
// Exact native signature: void __stdcall GameUnit_LoadState(GameUnit * this, InputStream * stream)
// Body: 0x00026334..0x000263b7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0008b3f8", "name": "ActTrigger_LoadState"}, {"address": "00078a28", "name": "CameraTrigger_LoadState"}, {"address": "000765cc", "name": "DoorTrigger_LoadState"}, {"address": "00071f98", "name": "EventTrigger_LoadState"}, {"address": "00054f2c", "name": "HideTrigger_LoadState"}, {"address": "0008f308", "name": "ItemTrigger_LoadState"}, {"address": "00053000", "name": "LightTrigger_LoadState"}, {"address": "0003f4c0", "name": "PickTrigger_LoadState"}, {"address": "00029a10", "name": "StayBox_LoadState"}, {"address": "00094a68", "name": "TalkTrigger_LoadState"}, {"address": "00026b64", "name": "Trap_LoadState"}, {"address": "00025eac", "name": "VisUnit_LoadState"}]
// callees: [{"address": "00118328", "name": "InputStream_ReadBoundsBE"}, {"address": "00117e18", "name": "InputStream_ReadInt32BE"}, {"address": "00118190", "name": "InputStream_ReadVec3BE"}]
// refs: ["0x00117e18", "0x00118190", "0x00118328"]


// Restore id, visibility, position, and both bounds. Unit type is consumed separately by the
// manager to construct the derived class; collision-enabled is not restored.

void GameUnit_LoadState(GameUnit *this,InputStream *stream)

{
  InputStream_ReadInt32BE(stream,&this->nUnitId);
  InputStream_ReadInt32BE(stream,&this->nVisible);
  InputStream_ReadVec3BE(stream,&this->position);
  InputStream_ReadBoundsBE(stream,(ObjectBounds *)&this->localBounds);
  InputStream_ReadBoundsBE(stream,(ObjectBounds *)&this->collisionBounds);
  return;
}


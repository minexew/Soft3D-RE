// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00032b24
// Existing name: Things_QueryPoint
// Exact native signature: GameUnit * __stdcall Things_QueryPoint(Things * this, Vec3 * point)
// Body: 0x00032b24..0x00032b73
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "00026914", "name": "GameUnit_QueryPoint"}]
// refs: ["0x00026914", "0x00032b58", "0x00032b68"]


// Delegates to GameUnit unless destruction has started.

GameUnit * Things_QueryPoint(Things *this,Vec3 *point)

{
  GameUnit *local_1c;
  
  if (this->nDestroying == 0) {
    local_1c = GameUnit_QueryPoint((GameUnit *)this,point);
  }
  else {
    local_1c = (GameUnit *)0x0;
  }
  return local_1c;
}


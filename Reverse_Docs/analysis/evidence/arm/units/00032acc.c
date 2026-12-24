// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00032acc
// Existing name: Things_QuerySegment
// Exact native signature: GameUnit * __stdcall Things_QuerySegment(Things * this, Vec3 * start, Vec3 * end)
// Body: 0x00032acc..0x00032b23
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "0002689c", "name": "GameUnit_QuerySegment"}]
// refs: ["0x0002689c", "0x00032b04", "0x00032b18"]


// Delegates to GameUnit unless destruction has started.

GameUnit * Things_QuerySegment(Things *this,Vec3 *start,Vec3 *end)

{
  GameUnit *local_20;
  
  if (this->nDestroying == 0) {
    local_20 = GameUnit_QuerySegment((GameUnit *)this,start,end);
  }
  else {
    local_20 = (GameUnit *)0x0;
  }
  return local_20;
}


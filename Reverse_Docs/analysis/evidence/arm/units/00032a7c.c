// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00032a7c
// Existing name: Things_QueryBounds
// Exact native signature: GameUnit * __stdcall Things_QueryBounds(Things * this, UnitBounds * bounds)
// Body: 0x00032a7c..0x00032acb
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "0002682c", "name": "GameUnit_QueryBounds"}]
// refs: ["0x0002682c", "0x00032ab0", "0x00032ac0"]


// Delegates to GameUnit unless destruction has started.

GameUnit * Things_QueryBounds(Things *this,UnitBounds *bounds)

{
  GameUnit *local_1c;
  
  if (this->nDestroying == 0) {
    local_1c = GameUnit_QueryBounds((GameUnit *)this,bounds);
  }
  else {
    local_1c = (GameUnit *)0x0;
  }
  return local_1c;
}


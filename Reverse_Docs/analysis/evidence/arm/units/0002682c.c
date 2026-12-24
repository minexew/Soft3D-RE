// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0002682c
// Existing name: GameUnit_QueryBounds
// Exact native signature: GameUnit * __stdcall GameUnit_QueryBounds(GameUnit * this, UnitBounds * bounds)
// Body: 0x0002682c..0x0002689b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00072260", "name": "Enemy_QueryBounds"}, {"address": "00032a7c", "name": "Things_QueryBounds"}]
// callees: [{"address": "000139cc", "name": "ObjectBounds_Overlap"}]
// refs: ["0x000139cc", "0x00026860", "0x00026888", "0x00026890"]


// Returns this on inclusive AABB overlap; otherwise null.

GameUnit * GameUnit_QueryBounds(GameUnit *this,UnitBounds *bounds)

{
  bool bVar1;
  GameUnit *local_1c;
  
  if (this->nCollisionEnabled == 0) {
    local_1c = (GameUnit *)0x0;
  }
  else {
    bVar1 = ObjectBounds_Overlap((ObjectBounds *)bounds,(ObjectBounds *)&this->collisionBounds);
    if (bVar1) {
      local_1c = this;
    }
    else {
      local_1c = (GameUnit *)0x0;
    }
  }
  return local_1c;
}


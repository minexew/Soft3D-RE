// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00026914
// Existing name: GameUnit_QueryPoint
// Exact native signature: GameUnit * __stdcall GameUnit_QueryPoint(GameUnit * this, Vec3 * point)
// Body: 0x00026914..0x00026983
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000721b8", "name": "Enemy_QueryPoint"}, {"address": "00032b24", "name": "Things_QueryPoint"}]
// callees: [{"address": "000223a0", "name": "ObjectBounds_ContainsPoint"}]
// refs: ["0x000223a0", "0x00026948", "0x00026970", "0x00026978"]


// Returns this when collision is enabled and the point lies inside all six inclusive bounds.

GameUnit * GameUnit_QueryPoint(GameUnit *this,Vec3 *point)

{
  bool bVar1;
  GameUnit *local_1c;
  
  if (this->nCollisionEnabled == 0) {
    local_1c = (GameUnit *)0x0;
  }
  else {
    bVar1 = ObjectBounds_ContainsPoint(point,(ObjectBounds *)&this->collisionBounds);
    if (bVar1) {
      local_1c = this;
    }
    else {
      local_1c = (GameUnit *)0x0;
    }
  }
  return local_1c;
}


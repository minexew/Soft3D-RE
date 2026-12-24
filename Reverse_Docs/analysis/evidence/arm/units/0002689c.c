// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0002689c
// Existing name: GameUnit_QuerySegment
// Exact native signature: GameUnit * __stdcall GameUnit_QuerySegment(GameUnit * this, Vec3 * start, Vec3 * end)
// Body: 0x0002689c..0x00026913
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00072208", "name": "Enemy_QuerySegment"}, {"address": "00032acc", "name": "Things_QuerySegment"}]
// callees: [{"address": "0012a564", "name": "Segment_IntersectsBounds"}]
// refs: ["0x000268d4", "0x00026900", "0x00026908", "0x0012a564"]


// Segment/AABB separating-axis test using half extents, direction, and three cross-product axes.

GameUnit * GameUnit_QuerySegment(GameUnit *this,Vec3 *start,Vec3 *end)

{
  int iVar1;
  GameUnit *local_20;
  
  if (this->nCollisionEnabled == 0) {
    local_20 = (GameUnit *)0x0;
  }
  else {
    iVar1 = Segment_IntersectsBounds(start,&end->nX,(int *)&this->collisionBounds);
    if (iVar1 == 0) {
      local_20 = (GameUnit *)0x0;
    }
    else {
      local_20 = this;
    }
  }
  return local_20;
}


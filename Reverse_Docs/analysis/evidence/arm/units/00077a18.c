// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00077a18
// Existing name: Creature_IsWithinRadius
// Exact native signature: bool __stdcall Creature_IsWithinRadius(Creature * this, Vec3 * center, Vec3 * unused)
// Body: 0x00077a18..0x00077a83
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "00129824", "name": "CalculateFixedPointDistance"}, {"address": "00011654", "name": "FixedLessEqual"}]
// refs: ["0x00011654", "0x00129824"]


// Native quirk: compute Length(center-position), then compare against the word at center+0x0c. The
// third register argument is never read. Native execution with adjacent word 0x5000/0x100 returns
// 1/0 independently of the ignored argument.

bool Creature_IsWithinRadius(Creature *this,Vec3 *center,Vec3 *unused)

{
  bool bVar1;
  int local_1c;
  Vec3 *local_18;
  Creature *local_14;
  
  local_18 = center;
  local_14 = this;
  local_1c = CalculateFixedPointDistance
                       (center,&(this->base_PhysicUnit).base_VisUnit.base_GameUnit.position);
                    // Second comparison pointer is center+0x0c, not the third function argument.
  bVar1 = FixedLessEqual(&local_1c,&local_18[1].nX);
  return bVar1;
}


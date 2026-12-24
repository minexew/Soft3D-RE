// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000dbf90
// Existing name: Things_MoveTowards
// Exact native signature: bool __stdcall Things_MoveTowards(Things * this, Vec3 * target, Fixed distance)
// Body: 0x000dbf90..0x000dc07b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0006cf08", "name": "GameSI_MoveThingTowards"}]
// callees: [{"address": "0001151c", "name": "FixedGreater"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "00013be0", "name": "FixedVec3_AddAssign"}, {"address": "00010f08", "name": "FixedVec3_Copy"}, {"address": "001296f4", "name": "FixedVec3_DistanceSquared"}, {"address": "00127b90", "name": "FixedVec3_Normalize"}, {"address": "00013c7c", "name": "FixedVec3_ScaleAssign"}, {"address": "00011054", "name": "FixedVec3_Subtract"}]
// refs: ["0x00010f08", "0x00011054", "0x00011158", "0x0001151c", "0x00013be0", "0x00013c7c", "0x000dc000", "0x00127b90", "0x001296f4"]


// Snaps and returns true within squared distance; otherwise moves one normalized step and returns
// false.

bool Things_MoveTowards(Things *this,Vec3 *target,Fixed distance)

{
  bool bVar1;
  Vec3 VStack_38;
  int local_24;
  int local_20;
  Fixed local_1c;
  Vec3 *local_18;
  Things *local_14;
  
  local_1c = distance;
  local_18 = target;
  local_14 = this;
  local_20 = FixedVec3_DistanceSquared
                       (target,&(this->base_PhysicUnit).base_VisUnit.base_GameUnit.position);
  if (-1 < local_20) {
    local_24 = FixedMultiply(&local_1c,&local_1c);
    bVar1 = FixedGreater(&local_20,&local_24);
    if (!bVar1) {
      FixedVec3_Copy(&(local_14->base_PhysicUnit).base_VisUnit.base_GameUnit.position.nX,
                     &local_18->nX);
      return true;
    }
  }
  FixedVec3_Subtract(&VStack_38,local_18,
                     &(local_14->base_PhysicUnit).base_VisUnit.base_GameUnit.position);
  FixedVec3_Normalize(&VStack_38,&VStack_38);
  FixedVec3_ScaleAssign((uint *)&VStack_38,local_1c);
  FixedVec3_AddAssign(&(local_14->base_PhysicUnit).base_VisUnit.base_GameUnit.position.nX,
                      &VStack_38.nX);
  return false;
}


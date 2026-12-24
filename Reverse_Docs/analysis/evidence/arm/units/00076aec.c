// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00076aec
// Existing name: Creature_HearSound
// Exact native signature: bool __stdcall Creature_HearSound(Creature * this, Vec3 * source, Fixed range, int soundId)
// Body: 0x00076aec..0x00076c93
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0006ac1c", "name": "GameSI_EnemyHearSound"}, {"address": "000680c0", "name": "GameSI_PlayerHearEnemy"}, {"address": "00067da8", "name": "GameSI_PlayerHearSound"}, {"address": "00068174", "name": "GameSI_PlayerHearThing"}]
// callees: [{"address": "00129824", "name": "CalculateFixedPointDistance"}, {"address": "0001de6c", "name": "FixedLess"}, {"address": "00010f08", "name": "FixedVec3_Copy"}, {"address": "00011454", "name": "FixedVec3_Equal"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}]
// refs: ["0x00010d60", "0x00010d98", "0x00010f08", "0x00011454", "0x0001de6c", "0x00076b74", "0x00076b8c", "0x00076bb4", "0x00076bd0", "0x00076bf0", "0x00076c80", "0x00076c88", "0x00129824"]


// Tracks distinct audible positions or sound ids and clears stale hearing state outside range.

bool Creature_HearSound(Creature *this,Vec3 *source,Fixed range,int soundId)

{
  bool bVar1;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  int local_24;
  int local_20;
  Fixed local_1c;
  Vec3 *local_18;
  Creature *local_14;
  
  local_20 = soundId;
  local_1c = range;
  local_18 = source;
  local_14 = this;
  local_24 = CalculateFixedPointDistance
                       (source,&(this->base_PhysicUnit).base_VisUnit.base_GameUnit.position);
  if ((local_24 < 0) || (bVar1 = FixedLess(&local_24,&local_1c), !bVar1)) {
    if (local_14->nLastHeardSound == local_20) {
      local_14->nLastHeardSound = -1;
    }
    bVar1 = FixedVec3_Equal(local_18,&local_14->lastHeardPosition);
    if (bVar1) {
      Fixed_Set(&uStack_28,0);
      Fixed_Copy(&(local_14->lastHeardPosition).nX,&uStack_28);
      Fixed_Set(&uStack_2c,0);
      Fixed_Copy(&(local_14->lastHeardPosition).nY,&uStack_2c);
      Fixed_Set(&uStack_30,0);
      Fixed_Copy(&(local_14->lastHeardPosition).nZ,&uStack_30);
    }
    bVar1 = false;
  }
  else if (local_20 < 0) {
    bVar1 = FixedVec3_Equal(local_18,&local_14->lastHeardPosition);
    if (bVar1) {
      bVar1 = false;
    }
    else {
      FixedVec3_Copy(&(local_14->lastHeardPosition).nX,&local_18->nX);
      bVar1 = true;
    }
  }
  else if (local_14->nLastHeardSound == local_20) {
    bVar1 = false;
  }
  else {
    local_14->nLastHeardSound = local_20;
    bVar1 = true;
  }
  return bVar1;
}


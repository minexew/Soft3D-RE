// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e768c
// Existing name: PhysicUnit_IsVelocityNearlyZero
// Exact native signature: bool __stdcall PhysicUnit_IsVelocityNearlyZero(PhysicUnit * this)
// Body: 0x000e768c..0x000e77b3
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000e74b4", "name": "PhysicUnit_MoveSimple"}, {"address": "000e6b78", "name": "PhysicUnit_MoveSlide"}]
// callees: [{"address": "0001155c", "name": "FixedAbs"}, {"address": "0001151c", "name": "FixedGreater"}, {"address": "00010d98", "name": "Fixed_Set"}]
// refs: ["0x00010d98", "0x0001151c", "0x0001155c", "0x000e76ec", "0x000e7738", "0x000e77a0", "0x000e77a8"]


// Tests X/Z below 0x28f and also Y in separate-axis mode.

bool PhysicUnit_IsVelocityNearlyZero(PhysicUnit *this)

{
  bool bVar1;
  int iStack_34;
  int local_30;
  int iStack_2c;
  int local_28;
  int iStack_24;
  int local_20;
  PhysicUnit *local_1c;
  
  local_1c = this;
  local_20 = FixedAbs(&(this->velocity).nX);
  Fixed_Set(&iStack_24,0x28f);
  bVar1 = FixedGreater(&local_20,&iStack_24);
  if (bVar1) {
    bVar1 = false;
  }
  else {
    local_28 = FixedAbs(&(local_1c->velocity).nZ);
    Fixed_Set(&iStack_2c,0x28f);
    bVar1 = FixedGreater(&local_28,&iStack_2c);
    if (bVar1) {
      bVar1 = false;
    }
    else {
      if ((local_1c->dwPhysicsFlags >> 9 & 1) != 0) {
        local_30 = FixedAbs(&(local_1c->velocity).nY);
        Fixed_Set(&iStack_34,0x28f);
        bVar1 = FixedGreater(&local_30,&iStack_34);
        if (bVar1) {
          return false;
        }
      }
      bVar1 = true;
    }
  }
  return bVar1;
}


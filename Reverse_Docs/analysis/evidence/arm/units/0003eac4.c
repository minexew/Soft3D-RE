// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0003eac4
// Existing name: StateMachine_Player_FindTransition
// Exact native signature: State_Player * __stdcall StateMachine_Player_FindTransition(StateMachine_Player * this, State_Player * state)
// Body: 0x0003eac4..0x0003eb53
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0003eac4", "name": "StateMachine_Player_FindTransition"}, {"address": "0003e9ac", "name": "StateMachine_Player_Update"}]
// callees: [{"address": "0003eac4", "name": "StateMachine_Player_FindTransition"}, {"address": "0003ea9c", "name": "State_Player_GetNext"}]
// refs: ["0x0003ea9c", "0x0003eac4", "0x0003eb0c", "0x0003eb44"]


// Polls next/child states first and uses the first non-null update result.

State_Player * StateMachine_Player_FindTransition(StateMachine_Player *this,State_Player *state)

{
  State_Player *state_00;
  State_Player *local_1c;
  
  local_1c = (State_Player *)0x0;
  state_00 = State_Player_GetNext(state);
  if (state_00 != (State_Player *)0x0) {
    local_1c = StateMachine_Player_FindTransition(this,state_00);
  }
  if (local_1c == (State_Player *)0x0) {
    local_1c = (State_Player *)(**(code **)((int)state->pVtable + 8))(state,&this[-0x59].pCurrent);
  }
  return local_1c;
}


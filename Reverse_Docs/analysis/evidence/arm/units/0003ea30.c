// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0003ea30
// Existing name: StateMachine_Player_ExitChain
// Exact native signature: void __stdcall StateMachine_Player_ExitChain(StateMachine_Player * this, State_Player * state)
// Body: 0x0003ea30..0x0003ea9b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0003e900", "name": "StateMachine_Player_Exit"}, {"address": "0003ea30", "name": "StateMachine_Player_ExitChain"}, {"address": "0003e884", "name": "StateMachine_Player_Reset"}, {"address": "0003e9ac", "name": "StateMachine_Player_Update"}]
// callees: [{"address": "0003ea30", "name": "StateMachine_Player_ExitChain"}, {"address": "0003ea9c", "name": "State_Player_GetNext"}]
// refs: ["0x0003ea30", "0x0003ea94", "0x0003ea9c"]


// Exits outer state then recursively exits next/child states.

void StateMachine_Player_ExitChain(StateMachine_Player *this,State_Player *state)

{
  State_Player *state_00;
  
  (**(code **)((int)state->pVtable + 4))(state,&this[-0x59].pCurrent);
  state_00 = State_Player_GetNext(state);
  if (state_00 != (State_Player *)0x0) {
    StateMachine_Player_ExitChain(this,state_00);
  }
  return;
}


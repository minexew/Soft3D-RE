// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0003e93c
// Existing name: StateMachine_Player_EnterChain
// Exact native signature: void __stdcall StateMachine_Player_EnterChain(StateMachine_Player * this, State_Player * state)
// Body: 0x0003e93c..0x0003e9ab
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0003cf38", "name": "Player_BeginHide"}, {"address": "0003cd94", "name": "Player_BeginQTE"}, {"address": "0003d1bc", "name": "Player_EnterFPS"}, {"address": "0003de80", "name": "Player_ExitHide"}, {"address": "0003ad28", "name": "Player_LoadAdultModel"}, {"address": "0003aaa4", "name": "Player_LoadYoungModel"}, {"address": "0003cbbc", "name": "Player_SetNavigationEnabled"}, {"address": "0003dfb4", "name": "Player_StartHeavyAttack"}, {"address": "0003dff8", "name": "Player_StartLightAttack"}, {"address": "0003e93c", "name": "StateMachine_Player_EnterChain"}, {"address": "0003e884", "name": "StateMachine_Player_Reset"}, {"address": "0003e9ac", "name": "StateMachine_Player_Update"}]
// callees: [{"address": "0003e93c", "name": "StateMachine_Player_EnterChain"}, {"address": "0003ea9c", "name": "State_Player_GetNext"}]
// refs: ["0x0003e93c", "0x0003e978", "0x0003ea9c"]


// Recursively enters next/child states before the outer state and updates current on return.

void StateMachine_Player_EnterChain(StateMachine_Player *this,State_Player *state)

{
  State_Player *state_00;
  
  state_00 = State_Player_GetNext(state);
  if (state_00 != (State_Player *)0x0) {
    StateMachine_Player_EnterChain(this,state_00);
  }
  (**(code **)state->pVtable)(state,&this[-0x59].pCurrent);
  this->pCurrent = state;
  return;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0003e730
// Existing name: StateMachine_Player_Ctor
// Exact native signature: StateMachine_Player * __stdcall StateMachine_Player_Ctor(StateMachine_Player * this, StateSet_Player * states)
// Body: 0x0003e730..0x0003e793
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0003867c", "name": "Player_Ctor"}, {"address": "00038234", "name": "Player_CtorDuplicate"}]
// callees: []
// refs: ["0x0003e794", "0x0003ed24<0x0013dd58", "0x0013dd58<0x0003e794"]


// Initializes null current/previous/pending states and stores the state set.

StateMachine_Player * StateMachine_Player_Ctor(StateMachine_Player *this,StateSet_Player *states)

{
  this->pVtable = PTR_vtable_StateMachine_Player_functions_0003e794;
  this->pCurrent = (State_Player *)0x0;
  this->pPreviousState = (State_Player *)0x0;
  this->pPendingState = (State_Player *)0x0;
  this->pStateSet = states;
  return this;
}


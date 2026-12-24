// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0003e9ac
// Existing name: StateMachine_Player_Update
// Exact native signature: void __stdcall StateMachine_Player_Update(StateMachine_Player * this)
// Body: 0x0003e9ac..0x0003ea2f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0003b4a4", "name": "Player_Update"}]
// callees: [{"address": "0003e93c", "name": "StateMachine_Player_EnterChain"}, {"address": "0003ea30", "name": "StateMachine_Player_ExitChain"}, {"address": "0003eac4", "name": "StateMachine_Player_FindTransition"}, {"address": "0003eb54", "name": "StateMachine_Player_SetPendingState"}]
// refs: ["0x0003e93c", "0x0003ea28", "0x0003ea30", "0x0003eac4", "0x0003eb54"]


// Finds transition child-first, exits old chain, enters new chain, then deletes any pending state.

void StateMachine_Player_Update(StateMachine_Player *this)

{
  State_Player *state;
  
  state = StateMachine_Player_FindTransition(this,this->pCurrent);
  if (state != (State_Player *)0x0) {
    StateMachine_Player_ExitChain(this,this->pCurrent);
    StateMachine_Player_EnterChain(this,state);
    if (this->pPendingState != (State_Player *)0x0) {
      StateMachine_Player_SetPendingState(this,this->pPendingState);
      this->pPendingState = (State_Player *)0x0;
    }
  }
  return;
}


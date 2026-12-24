// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0003e884
// Existing name: StateMachine_Player_Reset
// Exact native signature: void __stdcall StateMachine_Player_Reset(StateMachine_Player * this)
// Body: 0x0003e884..0x0003e8ff
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0003d278", "name": "Player_LoadState"}, {"address": "00039084", "name": "Player_Reset"}, {"address": "000395dc", "name": "Player_ResetForMap"}]
// callees: [{"address": "0003e93c", "name": "StateMachine_Player_EnterChain"}, {"address": "0003ea30", "name": "StateMachine_Player_ExitChain"}]
// refs: ["0x0003e8b8", "0x0003e93c", "0x0003ea30"]


// Exits current chain, gets initial state from the set, and enters the new chain.

void StateMachine_Player_Reset(StateMachine_Player *this)

{
  State_Player *pSVar1;
  
  if (this->pCurrent != (State_Player *)0x0) {
    StateMachine_Player_ExitChain(this,this->pCurrent);
  }
  pSVar1 = (State_Player *)
           (**(code **)this->pStateSet->pVtable)(this->pStateSet,&this[-0x59].pCurrent);
  this->pCurrent = pSVar1;
  StateMachine_Player_EnterChain(this,this->pCurrent);
  return;
}


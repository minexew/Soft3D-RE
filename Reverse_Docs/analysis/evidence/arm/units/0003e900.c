// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0003e900
// Existing name: StateMachine_Player_Exit
// Exact native signature: void __stdcall StateMachine_Player_Exit(StateMachine_Player * this)
// Body: 0x0003e900..0x0003e93b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0003ad28", "name": "Player_LoadAdultModel"}, {"address": "0003aaa4", "name": "Player_LoadYoungModel"}, {"address": "0003cbbc", "name": "Player_SetNavigationEnabled"}]
// callees: [{"address": "0003ea30", "name": "StateMachine_Player_ExitChain"}]
// refs: ["0x0003e934", "0x0003ea30"]


// Exits current and all parent states.

void StateMachine_Player_Exit(StateMachine_Player *this)

{
  if (this->pCurrent != (State_Player *)0x0) {
    StateMachine_Player_ExitChain(this,this->pCurrent);
  }
  return;
}


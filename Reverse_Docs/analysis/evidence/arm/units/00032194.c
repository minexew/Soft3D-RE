// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00032194
// Existing name: PlayerStateSet_RegisterState
// Exact native signature: void __stdcall PlayerStateSet_RegisterState(PlayerStateSet * this, int index, State_Player * state)
// Body: 0x00032194..0x000321d7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: []
// refs: []


// Stores state pointer at index*4+4 without ownership transfer.

void PlayerStateSet_RegisterState(PlayerStateSet *this,int index,State_Player *state)

{
  this->aStates[index] = state;
  return;
}


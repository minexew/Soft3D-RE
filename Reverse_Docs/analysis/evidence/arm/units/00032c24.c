// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00032c24
// Existing name: PlayerStateSet_GetInitialState
// Exact native signature: State_Player * __stdcall PlayerStateSet_GetInitialState(PlayerStateSet * this, Player * owner)
// Body: 0x00032c24..0x00032c4f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: []
// refs: []


// Returns registration slot zero.

State_Player * PlayerStateSet_GetInitialState(PlayerStateSet *this,Player *owner)

{
  return this->aStates[0];
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00036f14
// Existing name: State_Player_Register
// Exact native signature: void __stdcall State_Player_Register(undefined this, PlayerStateSet * states)
// Body: 0x00036f14..0x00036f63
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00032c50", "name": "PlayerStateSet_InitializeStates"}]
// callees: []
// refs: []


// Representative shared state slot 3: registers the state and sets enabled=true.

void State_Player_Register(int param_1,int *param_2)

{
  (**(code **)(*param_2 + 8))(param_2,0,param_1);
  *(undefined1 *)(param_1 + 4) = 1;
  return;
}


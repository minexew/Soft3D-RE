// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000f2c8c
// Existing name: StartGameEngineTimer
// Exact native signature: void __stdcall StartGameEngineTimer(Engine * this, uint targetFps)
// Body: 0x000f2c8c..0x000f2cdb
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0006ebc0", "name": "GameEngine_Init"}, {"address": "00070ee0", "name": "InitializeGameState"}]
// callees: [{"address": "0000f298", "name": "NullLog"}, {"address": "0013a19c", "name": "__aeabi_uidivmod"}]
// refs: ["0x0000f298", "0x000f2cdc", "0x000f4240", "0x0013a19c", "0x00155784", "0x0015d784<0x000f2cdc"]


// Set targetFps at Engine+0x14 and frameIntervalMicroseconds at +0x1c to 1000000/targetFps.
// GameEngine passes 17, yielding 58823 microseconds.

void StartGameEngineTimer(Engine *this,uint targetFps)

{
  uint uVar1;
  
  NullLog((wchar16 *)PTR_u_FPS_set_to___d_000f2cdc,targetFps);
  this->dwTargetFps = targetFps;
  uVar1 = __aeabi_uidivmod(DialogManager_Dtor,targetFps);
  this->dwFrameIntervalMicroseconds = uVar1;
  return;
}


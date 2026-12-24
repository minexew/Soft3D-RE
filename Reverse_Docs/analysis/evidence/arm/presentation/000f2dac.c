// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000f2dac
// Existing name: Engine_Suspend
// Exact native signature: void __stdcall Engine_Suspend(Engine * this)
// Body: 0x000f2dac..0x000f2e1f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000f3728", "name": "AudioManager_Pause"}, {"address": "000ae9ac", "name": "CPhoneServices_HandleEvent"}, {"address": "000a6f98", "name": "S3dVideo_Stop"}]
// refs: ["0x000a6f98", "0x000ae9ac", "0x000f2dd4", "0x000f2dfc", "0x000f3728"]


void Engine_Suspend(Engine *this)

{
  if (this->nRunning != 0) {
    S3dVideo_Stop(&this->video);
    if (this->pAudioManager != (void *)0x0) {
      AudioManager_Pause((int)this->pAudioManager);
    }
    this->nRunning = 0;
    CPhoneServices_HandleEvent((int *)&this->pTimerHelper1,0);
  }
  return;
}


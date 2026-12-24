// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000f2ce0
// Existing name: Engine_Start
// Exact native signature: void __stdcall Engine_Start(Engine * this)
// Body: 0x000f2ce0..0x000f2d83
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00137e38", "name": "CSymbian3rdAppView_StartEngine"}]
// callees: [{"address": "000ae9ac", "name": "CPhoneServices_HandleEvent"}, {"address": "000eecec", "name": "Input_ClearKey"}, {"address": "00071a84", "name": "Renderer_GetCurrentTexture"}, {"address": "000f36bc", "name": "Renderer_SetBackBufferPtr"}, {"address": "000a702c", "name": "S3dVideo_GetBackBufferPtr"}, {"address": "000a6f68", "name": "S3dVideo_Start"}, {"address": "000f367c", "name": "ScreenBlitter_SetTexture"}]
// refs: ["0x00071a84", "0x000a6f68", "0x000a702c", "0x000ae9ac", "0x000eecec", "0x000f2d08", "0x000f367c", "0x000f36bc"]


void Engine_Start(Engine *this)

{
  byte *backBuffer;
  undefined4 uVar1;
  
  if (this->nRunning == 0) {
    S3dVideo_Start(&this->video);
    backBuffer = S3dVideo_GetBackBufferPtr(&this->video);
    Renderer_SetBackBufferPtr((void *)this->pRenderer,backBuffer);
    uVar1 = Renderer_GetCurrentTexture(this->pRenderer);
    ScreenBlitter_SetTexture((int)this->pScreenBlitter,uVar1);
    this->nRunning = 1;
    Input_ClearKey(this->pInput);
    CPhoneServices_HandleEvent((int *)&this->pTimerHelper1,1);
  }
  return;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000f2ec4
// Existing name: Engine_RunFrame
// Exact native signature: void __stdcall Engine_RunFrame(Engine * this)
// Body: 0x000f2ec4..0x000f2ffb
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00137f78", "name": "CSymbian3rdAppView_RunFrame"}]
// callees: [{"address": "00113504", "name": "AudioManager_Update"}, {"address": "000f31bc", "name": "Engine_LimitFrameRate"}, {"address": "000f3138", "name": "Engine_RenderFrame"}, {"address": "000f30e8", "name": "Engine_UpdateFrame"}, {"address": "000eed30", "name": "Input_Update"}, {"address": "000f36bc", "name": "Renderer_SetBackBufferPtr"}, {"address": "000a702c", "name": "S3dVideo_GetBackBufferPtr"}, {"address": "000a705c", "name": "S3dVideo_Update"}]
// refs: ["0x000a702c", "0x000a705c", "0x000eed30", "0x000f2f24", "0x000f2f58", "0x000f2f84", "0x000f2fb8", "0x000f2fd4", "0x000f30e8", "0x000f3138", "0x000f31bc", "0x000f36bc", "0x00113504"]


// Verified native frame order and failure behavior.
// Back-buffer acquisition has no null early return. PreUpdate, queue-clearing Update,
// SubmitRenderables, PrepareRender, RenderFrame, PostUpdate, nonnull-audio Update, video Update,
// Input_Update, and frame limiting execute in that order. Video Update has no status test.

void Engine_RunFrame(Engine *this)

{
  byte *backBuffer;
  
  backBuffer = S3dVideo_GetBackBufferPtr(&this->video);
  Renderer_SetBackBufferPtr((void *)this->pRenderer,backBuffer);
  if (this->nPreUpdateEnabled != 0) {
    (**(code **)((this->base).vtable + 0x24))(this);
  }
  Engine_UpdateFrame(this);
  if (this->nSubmitEnabled != 0) {
    (**(code **)((this->base).vtable + 0x34))(this);
  }
  if (this->nPrepareEnabled != 0) {
    (**(code **)((this->base).vtable + 0x30))(this);
  }
  Engine_RenderFrame(this);
  if (this->nPostUpdateEnabled != 0) {
    (**(code **)((this->base).vtable + 0x28))(this);
  }
  if (this->pAudioManager != (void *)0x0) {
    AudioManager_Update(this->pAudioManager);
  }
  S3dVideo_Update(&this->video);
  Input_Update(this->pInput);
  Engine_LimitFrameRate(this);
  return;
}


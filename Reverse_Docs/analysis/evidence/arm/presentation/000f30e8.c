// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000f30e8
// Existing name: Engine_UpdateFrame
// Exact native signature: void __stdcall Engine_UpdateFrame(Engine * this)
// Body: 0x000f30e8..0x000f3137
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000f2ec4", "name": "Engine_RunFrame"}]
// callees: [{"address": "000f3778", "name": "Engine_SuspendEmpty"}, {"address": "00031874", "name": "RenderQueues_Clear"}]
// refs: ["0x00031874", "0x000f3778"]


void Engine_UpdateFrame(Engine *this)

{
  RenderQueues_Clear(this->pRenderQueues);
  Engine_SuspendEmpty();
  (**(code **)((this->base).vtable + 0x2c))(this);
  return;
}


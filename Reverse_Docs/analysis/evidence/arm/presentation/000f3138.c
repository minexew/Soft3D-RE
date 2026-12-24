// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000f3138
// Existing name: Engine_RenderFrame
// Exact native signature: void __stdcall Engine_RenderFrame(Engine * this)
// Body: 0x000f3138..0x000f31bb
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000f2ec4", "name": "Engine_RunFrame"}]
// callees: [{"address": "000f3840", "name": "Engine_ResumeEmpty"}, {"address": "000f7a7c", "name": "RenderQueues_RenderOverlayQueue"}, {"address": "000f7994", "name": "RenderQueues_RenderSceneQueues"}, {"address": "000f37c4", "name": "RenderQueues_SortFrameQueues"}, {"address": "000f3794", "name": "Renderer_Present"}]
// refs: ["0x000f31b4", "0x000f3794", "0x000f37c4", "0x000f3840", "0x000f7994", "0x000f7a7c"]


// Verified render order.
// An empty renderer helper runs first; frame queues are sorted by 0x000f37c4, scene queues 0-5
// render, overlay queue 6 renders, PostRender runs, then Renderer_Present executes only when +0x28
// is nonzero. There is no native FPS draw call.

void Engine_RenderFrame(Engine *this)

{
  Engine_ResumeEmpty();
  RenderQueues_SortFrameQueues(this->pRenderQueues);
  RenderQueues_RenderSceneQueues(this->pRenderQueues);
  RenderQueues_RenderOverlayQueue(this->pRenderQueues);
  (**(code **)((this->base).vtable + 0x38))(this);
  if (this->nRenderEnabled != 0) {
    Renderer_Present(this->pRenderer);
  }
  return;
}


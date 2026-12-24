// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0003173c
// Existing name: FadeShader_SetRenderer
// Exact native signature: void __stdcall FadeShader_SetRenderer(FadeShader * this, Renderer * renderer)
// Body: 0x0003173c..0x00031767
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0002badc", "name": "Scene_BindEngineServices"}]
// callees: []
// refs: []


// Stores FadeShader renderer at +0x14. Scene_BindEngineServices passes the scene renderer; this is
// not a ControlMap input setter.

void FadeShader_SetRenderer(FadeShader *this,Renderer *renderer)

{
  this->pRenderer = renderer;
  return;
}


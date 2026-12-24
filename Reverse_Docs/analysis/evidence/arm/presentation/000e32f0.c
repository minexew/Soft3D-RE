// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e32f0
// Existing name: FadeShader_Ctor
// Exact native signature: FadeShader * __stdcall FadeShader_Ctor(FadeShader * shader, void * descriptor)
// Body: 0x000e32f0..0x000e336b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0002a0f4", "name": "Scene_Ctor"}, {"address": "00029abc", "name": "Scene_CtorDuplicate"}]
// callees: [{"address": "000aeb30", "name": "BasicShader_Ctor"}, {"address": "00031020", "name": "Color565_Ctor"}]
// refs: ["0x00031020", "0x000aeb30", "0x000e336c", "0x000e4a88<0x0015c510", "0x00154510", "0x0015c510<0x000e336c"]


FadeShader * FadeShader_Ctor(FadeShader *shader,void *descriptor)

{
  BasicShader_Ctor((undefined4 *)shader,descriptor);
  (shader->base).pVtable = PTR_vtable_FadeShader_functions_000e336c;
  shader->nActive = 0;
  shader->nCompleted = 0;
  Color565_Ctor((undefined1 *)&shader->wColor);
  shader->nFrame = 0;
  shader->nFrameCount = 0;
  return shader;
}


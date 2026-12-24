// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e2710
// Existing name: MotionBlurShader_Ctor
// Exact native signature: MotionBlurShader * __stdcall MotionBlurShader_Ctor(MotionBlurShader * shader, void * descriptor)
// Body: 0x000e2710..0x000e279b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0002a0f4", "name": "Scene_Ctor"}, {"address": "00029abc", "name": "Scene_CtorDuplicate"}]
// callees: [{"address": "000a7578", "name": "AllocateMemory"}, {"address": "000aeb30", "name": "BasicShader_Ctor"}]
// refs: ["0x000a7578", "0x000aeb30", "0x000e279c", "0x000e2820<0x0015c540", "0x00154540", "0x0015c540<0x000e279c"]


MotionBlurShader * MotionBlurShader_Ctor(MotionBlurShader *shader,void *descriptor)

{
  uint *puVar1;
  
  BasicShader_Ctor((undefined4 *)shader,descriptor);
  (shader->base).pVtable = PTR_vtable_MotionBlurShader_functions_000e279c;
  puVar1 = AllocateMemory((shader->base).nWidth * (shader->base).nHeight * 4);
  shader->pHistory = puVar1;
  return shader;
}


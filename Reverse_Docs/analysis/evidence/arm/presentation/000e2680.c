// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e2680
// Existing name: MotionBlurShader_CtorDuplicate
// Exact native signature: MotionBlurShader * __stdcall MotionBlurShader_CtorDuplicate(MotionBlurShader * shader, void * descriptor)
// Body: 0x000e2680..0x000e270b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000a7578", "name": "AllocateMemory"}, {"address": "000aeb30", "name": "BasicShader_Ctor"}]
// refs: ["0x000a7578", "0x000aeb30", "0x000e270c", "0x000e2820<0x0015c540", "0x00154540", "0x0015c540<0x000e270c"]


MotionBlurShader * MotionBlurShader_CtorDuplicate(MotionBlurShader *shader,void *descriptor)

{
  uint *puVar1;
  
  BasicShader_Ctor((undefined4 *)shader,descriptor);
  (shader->base).pVtable = PTR_vtable_MotionBlurShader_functions_000e270c;
  puVar1 = AllocateMemory((shader->base).nWidth * (shader->base).nHeight * 4);
  shader->pHistory = puVar1;
  return shader;
}


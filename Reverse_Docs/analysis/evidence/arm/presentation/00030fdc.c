// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00030fdc
// Existing name: GrayShader_Ctor
// Exact native signature: GrayShader * __stdcall GrayShader_Ctor(GrayShader * shader, void * descriptor)
// Body: 0x00030fdc..0x0003101b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0002a0f4", "name": "Scene_Ctor"}, {"address": "00029abc", "name": "Scene_CtorDuplicate"}]
// callees: [{"address": "000aeb30", "name": "BasicShader_Ctor"}]
// refs: ["0x0003101c", "0x000aeb30", "0x000e4a30<0x0015c528", "0x00154528", "0x0015c528<0x0003101c"]


GrayShader * GrayShader_Ctor(GrayShader *shader,void *descriptor)

{
  BasicShader_Ctor((undefined4 *)shader,descriptor);
  (shader->base).pVtable = PTR_vtable_GrayShader_functions_0003101c;
  return shader;
}


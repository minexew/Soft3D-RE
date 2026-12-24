// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00030f98
// Existing name: BlindShader_Ctor
// Exact native signature: BlindShader * __stdcall BlindShader_Ctor(BlindShader * shader, void * descriptor)
// Body: 0x00030f98..0x00030fd7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0002a0f4", "name": "Scene_Ctor"}, {"address": "00029abc", "name": "Scene_CtorDuplicate"}]
// callees: [{"address": "000aeb30", "name": "BasicShader_Ctor"}]
// refs: ["0x00030fd8", "0x000aeb30", "0x000e4c58<0x0015c4c8", "0x001544c8", "0x0015c4c8<0x00030fd8"]


BlindShader * BlindShader_Ctor(BlindShader *shader,void *descriptor)

{
  BasicShader_Ctor((undefined4 *)shader,descriptor);
  (shader->base).pVtable = PTR_vtable_BlindShader_functions_00030fd8;
  return shader;
}


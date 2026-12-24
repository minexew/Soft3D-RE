// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e3908
// Existing name: InkShader_Ctor
// Exact native signature: InkShader * __stdcall InkShader_Ctor(InkShader * shader, void * descriptor)
// Body: 0x000e3908..0x000e39a3
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0002a0f4", "name": "Scene_Ctor"}, {"address": "00029abc", "name": "Scene_CtorDuplicate"}]
// callees: [{"address": "000aeb30", "name": "BasicShader_Ctor"}, {"address": "0000f258", "name": "S3dBase_Ctor"}, {"address": "000e47e8", "name": "S3dTimer_Ctor"}]
// refs: ["0x0000f258", "0x000aeb30", "0x000e39a4", "0x000e39a8", "0x000e47e8", "0x000e4b38<0x0015c4f8", "0x000e4b40<0x0015c4e0", "0x001544e0", "0x001544f8", "0x0015c4e0<0x000e39a4", "0x0015c4f8<0x000e39a8"]


InkShader * InkShader_Ctor(InkShader *shader,void *descriptor)

{
  BasicShader_Ctor((undefined4 *)shader,descriptor);
  S3dBase_Ctor(&shader->secondaryBase);
  (shader->base).pVtable = PTR_vtable_InkShader_functions_000e39a4;
  (shader->secondaryBase).vtable = PTR_vtable_InkShader_functions_secondary_14_000e39a8;
  shader->nActive = 0;
  shader->nCompleted = 0;
  shader->pEngine = (Engine *)0x0;
  S3dTimer_Ctor(&shader->timer);
  shader->pPreviousDestination = (uint *)0x0;
  return shader;
}


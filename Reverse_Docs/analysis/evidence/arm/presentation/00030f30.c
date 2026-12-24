// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00030f30
// Existing name: TwistShader_Ctor
// Exact native signature: TwistShader * __stdcall TwistShader_Ctor(TwistShader * shader, void * descriptor)
// Body: 0x00030f30..0x00030f93
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0002a0f4", "name": "Scene_Ctor"}, {"address": "00029abc", "name": "Scene_CtorDuplicate"}]
// callees: [{"address": "000aeb30", "name": "BasicShader_Ctor"}]
// refs: ["0x00030f94", "0x000aeb30", "0x000e4d08<0x0015c4b0", "0x001544b0", "0x0015c4b0<0x00030f94"]


TwistShader * TwistShader_Ctor(TwistShader *shader,void *descriptor)

{
  BasicShader_Ctor((undefined4 *)shader,descriptor);
  (shader->base).pVtable = PTR_vtable_TwistShader_functions_00030f94;
  shader->nAmplitude = 2;
  shader->nOffset = 0;
  shader->nVelocity = 1;
  return shader;
}


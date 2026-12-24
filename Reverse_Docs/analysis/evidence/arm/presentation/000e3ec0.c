// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e3ec0
// Existing name: InkShader_SetEngine
// Exact native signature: void __stdcall InkShader_SetEngine(InkShader * shader, Engine * engine)
// Body: 0x000e3ec0..0x000e3eff
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000e4988", "name": "InkShader_SetEngineSecondaryThunk"}]
// callees: [{"address": "0000f350", "name": "S3dBase_SetEngine"}]
// refs: ["0x0000f350"]


void InkShader_SetEngine(InkShader *shader,Engine *engine)

{
  S3dBase_SetEngine(&(shader->timer).base,engine);
  S3dBase_SetEngine(&shader->secondaryBase,engine);
  return;
}


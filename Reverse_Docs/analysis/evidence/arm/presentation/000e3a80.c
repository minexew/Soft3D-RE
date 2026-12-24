// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e3a80
// Existing name: InkShader_StopInk
// Exact native signature: void __stdcall InkShader_StopInk(InkShader * shader)
// Body: 0x000e3a80..0x000e3ae3
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0002e634", "name": "Scene_PostUpdate"}, {"address": "0002ec28", "name": "Scene_ReturnToMainMenu"}]
// callees: [{"address": "000f308c", "name": "Engine_SetPrepareEnabled"}, {"address": "000f305c", "name": "Engine_SetSubmitEnabled"}]
// refs: ["0x000e3ac4", "0x000f305c", "0x000f308c"]


void InkShader_StopInk(InkShader *shader)

{
  if (shader->pEngine != (Engine *)0x0) {
    Engine_SetSubmitEnabled(shader->pEngine,1);
    Engine_SetPrepareEnabled(shader->pEngine,1);
  }
  shader->nCompleted = 1;
  shader->nActive = 0;
  return;
}


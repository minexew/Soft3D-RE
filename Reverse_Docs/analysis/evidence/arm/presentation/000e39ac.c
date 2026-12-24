// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e39ac
// Existing name: InkShader_Reset
// Exact native signature: void __stdcall InkShader_Reset(InkShader * shader)
// Body: 0x000e39ac..0x000e39df
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0002e634", "name": "Scene_PostUpdate"}, {"address": "0002ec28", "name": "Scene_ReturnToMainMenu"}]
// callees: []
// refs: []


void InkShader_Reset(InkShader *shader)

{
  shader->nActive = 0;
  shader->nCompleted = 0;
  return;
}


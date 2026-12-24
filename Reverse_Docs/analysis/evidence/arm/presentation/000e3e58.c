// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e3e58
// Existing name: InkShader_IsCompleted
// Exact native signature: bool __stdcall InkShader_IsCompleted(InkShader * shader)
// Body: 0x000e3e58..0x000e3e8b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0002e634", "name": "Scene_PostUpdate"}]
// callees: []
// refs: []


bool InkShader_IsCompleted(InkShader *shader)

{
  return shader->nCompleted != 0;
}


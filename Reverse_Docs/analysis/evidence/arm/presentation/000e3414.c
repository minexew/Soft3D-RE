// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e3414
// Existing name: FadeShader_IsCompleted
// Exact native signature: bool __stdcall FadeShader_IsCompleted(FadeShader * shader)
// Body: 0x000e3414..0x000e3447
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00065820", "name": "GameSI_FadeIn"}, {"address": "000656dc", "name": "GameSI_FadeOut"}, {"address": "0002c3e0", "name": "Scene_LoadDay"}]
// callees: []
// refs: []


bool FadeShader_IsCompleted(FadeShader *shader)

{
  return shader->nCompleted != 0;
}


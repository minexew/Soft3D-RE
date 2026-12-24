// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e3448
// Existing name: FadeShader_IsActive
// Exact native signature: bool __stdcall FadeShader_IsActive(FadeShader * shader)
// Body: 0x000e3448..0x000e347b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00065820", "name": "GameSI_FadeIn"}, {"address": "000656dc", "name": "GameSI_FadeOut"}, {"address": "0008fabc", "name": "Ghost_Update"}, {"address": "0002ca50", "name": "Scene_BeginMapLoad"}]
// callees: []
// refs: []


bool FadeShader_IsActive(FadeShader *shader)

{
  return shader->nActive != 0;
}


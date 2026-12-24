// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e2928
// Existing name: MotionBlurShader_ResetHistory
// Exact native signature: void __stdcall MotionBlurShader_ResetHistory(MotionBlurShader * shader)
// Body: 0x000e2928..0x000e294f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000672e4", "name": "GameSI_SelectPresentationShader"}]
// callees: []
// refs: []


// Request history initialization from current destination on next Render. The ARM constructor does
// not initialize this flag.

void MotionBlurShader_ResetHistory(MotionBlurShader *shader)

{
  shader->nResetHistory = 1;
  return;
}


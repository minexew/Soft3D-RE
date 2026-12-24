// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e347c
// Existing name: FadeShader_Complete
// Exact native signature: void __stdcall FadeShader_Complete(FadeShader * shader)
// Body: 0x000e347c..0x000e34cf
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000e34d0", "name": "FadeShader_Render"}, {"address": "00065820", "name": "GameSI_FadeIn"}, {"address": "000656dc", "name": "GameSI_FadeOut"}, {"address": "000672e4", "name": "GameSI_SelectPresentationShader"}, {"address": "0004d650", "name": "HelpDlg_Update"}]
// callees: [{"address": "00031d8c", "name": "Renderer_SelectShader"}]
// refs: ["0x00031d8c", "0x000e34c8"]


// Complete fade: completed=1, active=0. Fade-in (fadeOut==0) also restores the default renderer
// shader.

void FadeShader_Complete(FadeShader *shader)

{
  shader->nCompleted = 1;
  shader->nActive = 0;
  if (shader->nFadeOut == 0) {
    Renderer_SelectShader(shader->pRenderer,(BasicShader *)0x0);
  }
  return;
}


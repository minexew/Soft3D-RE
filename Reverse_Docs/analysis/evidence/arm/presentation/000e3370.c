// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e3370
// Existing name: FadeShader_StartFade
// Exact native signature: void __stdcall FadeShader_StartFade(FadeShader * shader, uchar fadeOut, ushort color, int frameCount, int mode)
// Body: 0x000e3370..0x000e3413
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0008e084", "name": "BullyDay3_UpdateQte"}, {"address": "00065820", "name": "GameSI_FadeIn"}, {"address": "000656dc", "name": "GameSI_FadeOut"}, {"address": "0004d650", "name": "HelpDlg_Update"}, {"address": "00017b04", "name": "Lord_UpdateEncounter"}, {"address": "0002ca50", "name": "Scene_BeginMapLoad"}, {"address": "0002c3e0", "name": "Scene_LoadDay"}, {"address": "0002d100", "name": "Scene_Update"}, {"address": "000946d8", "name": "TalkTrigger_FinishDialogue"}, {"address": "000941ac", "name": "TalkTrigger_StartDialogue"}, {"address": "00093b70", "name": "TalkTrigger_Update"}]
// callees: [{"address": "00031d8c", "name": "Renderer_SelectShader"}, {"address": "0013a21c", "name": "memcpy"}]
// refs: ["0x00031d8c", "0x0013a21c"]


// Start fade: reset frame/completion, activate, store target/color/mode, and select this shader
// through pRenderer.

void FadeShader_StartFade(FadeShader *shader,uchar fadeOut,ushort color,int frameCount,int mode)

{
  ushort local_20 [5];
  uchar local_15;
  FadeShader *local_14;
  
  shader->nFrameCount = frameCount;
  shader->nFadeOut = (uint)fadeOut;
  local_20[0] = color;
  local_15 = fadeOut;
  local_14 = shader;
  memcpy(&shader->wColor,local_20,2);
  local_14->nActive = 1;
  local_14->nCompleted = 0;
  local_14->nFrame = 0;
  local_14->nMode = mode;
  Renderer_SelectShader(local_14->pRenderer,&local_14->base);
  return;
}


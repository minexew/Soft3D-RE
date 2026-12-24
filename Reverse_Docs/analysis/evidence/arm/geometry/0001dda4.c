// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0001dda4
// Existing name: PackRgb565
// Exact native signature: byte * __stdcall PackRgb565(byte * output, byte red, byte green, byte blue)
// Body: 0x0001dda4..0x0001de6b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0004bbc8", "name": "AboutDlg_Update"}, {"address": "0008e084", "name": "BullyDay3_UpdateQte"}, {"address": "00095a50", "name": "DebugConsole_Update"}, {"address": "00076484", "name": "DoorTrigger_OpenDoor"}, {"address": "000af940", "name": "FogShader_BuildColorTable"}, {"address": "00065820", "name": "GameSI_FadeIn"}, {"address": "000656dc", "name": "GameSI_FadeOut"}, {"address": "00066fc8", "name": "GameSI_SetFog"}, {"address": "000659ac", "name": "GameSI_SetLoadMapParams"}, {"address": "0005e570", "name": "GameUIDlg_RenderDialog"}, {"address": "0005cf24", "name": "GameUIDlg_RenderFiles"}, {"address": "0005ad28", "name": "GameUIDlg_RenderInventory"}, {"address": "0005af24", "name": "GameUIDlg_RenderMap"}, {"address": "0005e3e8", "name": "GameUIDlg_RenderSubtitle"}, {"address": "000566cc", "name": "GameUIDlg_Update"}, {"address": "0004dd84", "name": "HelpDlg_DrawCredits"}, {"address": "0004d650", "name": "HelpDlg_Update"}, {"address": "00070ee0", "name": "InitializeGameState"}, {"address": "00017b04", "name": "Lord_UpdateEncounter"}, {"address": "000507f4", "name": "MainUIDlg_DrawAuthorization"}, {"address": "000ebad4", "name": "Object_RenderWireframe"}, {"address": "000302fc", "name": "Scene_DrawAuthorization"}, {"address": "0002c3e0", "name": "Scene_LoadDay"}, {"address": "0002d100", "name": "Scene_Update"}, {"address": "000d48f8", "name": "ScreenBlitter_Clear"}, {"address": "000946d8", "name": "TalkTrigger_FinishDialogue"}, {"address": "000941ac", "name": "TalkTrigger_StartDialogue"}, {"address": "00093b70", "name": "TalkTrigger_Update"}]
// callees: []
// refs: []


// Pack RGB565 into caller storage. Each argument is narrowed to its low unsigned byte; R>>3 -> bits
// 11..15, G>>2 -> bits 5..10, B>>3 -> bits 0..4; little-endian 16-bit store.

byte * PackRgb565(byte *output,byte red,byte green,byte blue)

{
  int iVar1;
  
  iVar1 = (uint)(green >> 2) << 5;
  *output = blue >> 3 | (byte)iVar1;
  output[1] = (byte)(((uint)(red >> 3) << 0xb) >> 8) | (byte)((uint)iVar1 >> 8);
  return output;
}


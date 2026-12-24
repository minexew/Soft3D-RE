// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00061d0c
// Existing name: PackRgb565Void
// Exact native signature: void __stdcall PackRgb565Void(uint8_t * output, uint8_t red, uint8_t green, uint8_t blue)
// Body: 0x00061d0c..0x00061dcb
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000e3f00", "name": "BlindShader_Render"}, {"address": "00096030", "name": "DebugConsole_Render"}, {"address": "000f0624", "name": "FakeShadow_Ctor"}, {"address": "000f1270", "name": "FakeShadow_SetColor"}, {"address": "0005e570", "name": "GameUIDlg_RenderDialog"}, {"address": "0005e3e8", "name": "GameUIDlg_RenderSubtitle"}, {"address": "000e3ae4", "name": "InkShader_Render"}, {"address": "000ed990", "name": "SojMaterial_Parse"}, {"address": "000e0ed4", "name": "StringManager_DrawStringAtPoint"}, {"address": "000e0804", "name": "StringManager_DrawStringInRect"}, {"address": "000e00dc", "name": "StringManager_DrawStringInRectWithAnchorByIndex"}, {"address": "000df828", "name": "StringManager_DrawStringRangeInRectByIndex"}]
// callees: []
// refs: []


// PackRgb565Void performs the same two RGB565 output-byte stores as PackRgb565 at 0x1dda4 but omits
// the final LDR output/MOV r0,output. Its residual r0 is the packed word, not an output-pointer
// return. All 23 native call sites were raw-checked and none consume r0 on the normal continuation.
// Portable PackRgb565's uint16 return is a host adapter; no second packing algorithm is needed.

void PackRgb565Void(uint8_t *output,uint8_t red,uint8_t green,uint8_t blue)

{
  int iVar1;
  
  iVar1 = (uint)(green >> 2) << 5;
  *output = blue >> 3 | (byte)iVar1;
  output[1] = (byte)(((uint)(red >> 3) << 0xb) >> 8) | (byte)((uint)iVar1 >> 8);
  return;
}


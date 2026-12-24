// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00071c14
// Existing name: Raster_SetShaderEnabled
// Exact native signature: undefined __stdcall Raster_SetShaderEnabled(int param_1, undefined4 param_2)
// Body: 0x00071c14..0x00071c5f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00071bdc", "name": "Renderer_SetShaderEnabled"}]
// callees: [{"address": "000aec50", "name": "BasicShader_SetEnabled"}]
// refs: ["0x000aec50"]


void Raster_SetShaderEnabled(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x1a88) = param_2;
  BasicShader_SetEnabled(*(int *)(param_1 + 0x1a7c),param_2);
  return;
}


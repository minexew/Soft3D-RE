// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000aec50
// Existing name: BasicShader_SetEnabled
// Exact native signature: undefined __stdcall BasicShader_SetEnabled(int param_1, undefined4 param_2)
// Body: 0x000aec50..0x000aec97
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00031dc4", "name": "Raster_SelectShader"}, {"address": "0003193c", "name": "Raster_SetFogEnabled"}, {"address": "00071c14", "name": "Raster_SetShaderEnabled"}]
// callees: []
// refs: ["0x000aec90"]


void BasicShader_SetEnabled(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x10) = param_2;
  if (*(int *)(param_1 + 0x10) == 0) {
    *(undefined4 *)(param_1 + 0x10) = 1;
  }
  return;
}


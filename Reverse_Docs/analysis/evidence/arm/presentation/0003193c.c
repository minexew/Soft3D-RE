// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0003193c
// Existing name: Raster_SetFogEnabled
// Exact native signature: undefined __stdcall Raster_SetFogEnabled(int param_1, char param_2)
// Body: 0x0003193c..0x000319e3
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000318e8", "name": "Renderer_SetFogEnabled"}]
// callees: [{"address": "000aec50", "name": "BasicShader_SetEnabled"}]
// refs: ["0x0003199c", "0x000319b8", "0x000aec50"]


void Raster_SetFogEnabled(int param_1,char param_2)

{
  *(char *)(param_1 + 0x1e4f) = param_2;
  if (param_2 == '\0') {
    *(undefined4 *)(param_1 + 0x1a7c) = *(undefined4 *)(param_1 + 0x1a80);
  }
  else {
    *(undefined4 *)(param_1 + 0x1a7c) = *(undefined4 *)(param_1 + 0x1a84);
  }
  BasicShader_SetEnabled(*(int *)(param_1 + 0x1a7c),*(undefined4 *)(param_1 + 0x1a88));
  return;
}


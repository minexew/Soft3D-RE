// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000ca118
// Existing name: Raster_Present
// Exact native signature: undefined __stdcall Raster_Present(int param_1)
// Body: 0x000ca118..0x000ca193
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000f3794", "name": "Renderer_Present"}]
// callees: [{"address": "00071a5c", "name": "GetTexturePixels"}]
// refs: ["0x00071a5c"]


void Raster_Present(int param_1)

{
  void *pvVar1;
  
  pvVar1 = GetTexturePixels(*(void **)(param_1 + 0x1a68));
  (**(code **)(**(int **)(param_1 + 0x1a7c) + 8))
            (*(undefined4 *)(param_1 + 0x1a7c),pvVar1,*(undefined4 *)(param_1 + 0x1a60));
  return;
}


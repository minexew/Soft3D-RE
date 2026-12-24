// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000f3794
// Existing name: Renderer_Present
// Exact native signature: undefined __stdcall Renderer_Present(int param_1)
// Body: 0x000f3794..0x000f37c3
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000f3138", "name": "Engine_RenderFrame"}]
// callees: [{"address": "000ca118", "name": "Raster_Present"}]
// refs: ["0x000ca118"]


void Renderer_Present(int param_1)

{
  Raster_Present(*(int *)(param_1 + 0x1a374));
  return;
}


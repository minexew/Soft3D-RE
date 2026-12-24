// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000b5918
// Existing name: Raster_SetTextureEnabled
// Exact native signature: void __stdcall Raster_SetTextureEnabled(Raster * this, uchar enabled)
// Body: 0x000b5918..0x000b594f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000b2d54", "name": "Renderer_ClipAndRasterizeTriangle"}]
// callees: []
// refs: []


void Raster_SetTextureEnabled(Raster *this,uchar enabled)

{
  this->aRemainingState[0x3c1] = enabled;
  return;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000eeb08
// Existing name: Raster_GetDepth
// Exact native signature: ushort __stdcall Raster_GetDepth(Raster * this, int x, int y)
// Body: 0x000eeb08..0x000eeb7f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000eeac0", "name": "Renderer_GetDepth"}]
// callees: [{"address": "00071a5c", "name": "GetTexturePixels"}]
// refs: ["0x00071a5c"]


// Read the high 16-bit depth word at (x,y) from the packed framebuffer.

ushort Raster_GetDepth(Raster *this,int x,int y)

{
  void *pvVar1;
  int iVar2;
  
  iVar2 = this->nWidth;
  pvVar1 = GetTexturePixels(this->pCurrentTexture);
  return *(ushort *)((int)pvVar1 + (y * iVar2 + x) * 4 + 2);
}


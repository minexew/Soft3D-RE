// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000ce804
// Existing name: Texture_FillColor32
// Exact native signature: void __stdcall Texture_FillColor32(Raster * raster, int x, int y, int count, uint color)
// Body: 0x000ce804..0x000ce8a3
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00106d14", "name": "Renderer_WriteColor32"}]
// callees: [{"address": "00071a5c", "name": "GetTexturePixels"}]
// refs: ["0x00071a5c", "0x000ce89c"]


// Writes count complete 32-bit target pixels. Native body has no clipping and uses a do/while loop.

void Texture_FillColor32(Raster *raster,int x,int y,int count,uint color)

{
  void *pvVar1;
  int iVar2;
  uint *local_2c;
  int local_28;
  
  iVar2 = raster->nWidth;
  pvVar1 = GetTexturePixels(raster->pCurrentTexture);
  local_2c = (uint *)((y * iVar2 + x) * 4 + (int)pvVar1);
  local_28 = count;
  do {
    *local_2c = color;
    local_2c = local_2c + 1;
    local_28 = local_28 + -1;
  } while (local_28 != 0);
  return;
}


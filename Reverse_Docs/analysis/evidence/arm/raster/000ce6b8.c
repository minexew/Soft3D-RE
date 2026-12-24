// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000ce6b8
// Existing name: Texture_FillColor16
// Exact native signature: void __stdcall Texture_FillColor16(Raster * raster, int x, int y, int count, ushort color)
// Body: 0x000ce6b8..0x000ce757
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "00071a5c", "name": "GetTexturePixels"}]
// refs: ["0x00071a5c", "0x000ce750"]


// Writes count RGB565 low halfwords at 4-byte target pixels, preserving high/depth halfwords.
// Native body has no clipping and uses a do/while loop.

void Texture_FillColor16(Raster *raster,int x,int y,int count,ushort color)

{
  void *pvVar1;
  int iVar2;
  ushort *local_2c;
  int local_28;
  
  iVar2 = raster->nWidth;
  pvVar1 = GetTexturePixels(raster->pCurrentTexture);
  local_2c = (ushort *)((y * iVar2 + x) * 4 + (int)pvVar1);
  local_28 = count;
  do {
    *local_2c = color;
    local_2c = local_2c + 2;
    local_28 = local_28 + -1;
  } while (local_28 != 0);
  return;
}


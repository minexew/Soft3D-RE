// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000c80bc
// Existing name: ScreenBlitter_BlendSecondaryAlpha
// Exact native signature: void __stdcall ScreenBlitter_BlendSecondaryAlpha(uint16_t * destination, uint16_t * source, uint8_t alpha)
// Body: 0x000c80bc..0x000c82e7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000b6c20", "name": "Raster_InnerLoop09_TextureDetail"}, {"address": "000b7b34", "name": "Raster_InnerLoop14_LitTextureDetail"}, {"address": "000b8a34", "name": "Raster_InnerLoop19_KeyedTextureDetail"}, {"address": "000b99d4", "name": "Raster_InnerLoop24_KeyedLitTextureDetail"}, {"address": "000bb174", "name": "Raster_InnerLoop34_DepthTextureDetail"}, {"address": "000bc218", "name": "Raster_InnerLoop39_DepthLitTextureDetail"}, {"address": "000bd2a8", "name": "Raster_InnerLoop44_DepthKeyedTextureDetail"}, {"address": "000be3d8", "name": "Raster_InnerLoop49_DepthKeyedLitTextureDetail"}, {"address": "000bfc0c", "name": "Raster_InnerLoop59_WriteTextureDetail"}, {"address": "000c0cec", "name": "Raster_InnerLoop64_WriteLitTextureDetail"}, {"address": "000c1db8", "name": "Raster_InnerLoop69_WriteKeyedTextureDetail"}, {"address": "000c2f24", "name": "Raster_InnerLoop74_WriteKeyedLitTextureDetail"}, {"address": "000c4688", "name": "Raster_InnerLoop84_TestWriteTextureDetail"}, {"address": "000c5610", "name": "Raster_InnerLoop89_TestWriteLitTextureDetail"}, {"address": "000c6768", "name": "Raster_InnerLoop94_TestWriteKeyedTextureDetail"}, {"address": "000c7960", "name": "Raster_InnerLoop99_TestWriteKeyedLitTextureDetail"}, {"address": "000d3500", "name": "ScreenBlitter_ScaledSecondary"}, {"address": "000d32c8", "name": "ScreenBlitter_UnscaledSecondary"}]
// callees: []
// refs: ["0x0000f800", "0x000c80ec", "0x000c815c", "0x000c82e0"]


// Secondary-alpha helper mutates destination: alpha<=1 preserves it, alpha>=31 copies source,
// otherwise packed 5/6/5 interpolation uses wrapping 32-bit intermediate arithmetic. Extract red
// >>15, green >>10, blue >>5. Native differential covers thresholds and real logo destination
// 0x18c4/source0/alpha2 -> 0x10a3.

void ScreenBlitter_BlendSecondaryAlpha(uint16_t *destination,uint16_t *source,uint8_t alpha)

{
  int iVar1;
  uint16_t uVar2;
  uint uVar3;
  
  if (1 < alpha) {
    if (alpha < 0x1f) {
      uVar3 = (*(byte *)((int)destination + 1) & 0xf8) << 0x12 | (*destination & 0x7e0) << 5 |
              (byte)*destination & 0x1f;
      uVar3 = uVar3 * 0x20 +
              (((*(byte *)((int)source + 1) & 0xf8) << 0x12 | (*source & 0x7e0) << 5 |
               (byte)*source & 0x1f) - uVar3) * (uint)alpha;
      iVar1 = (int)(uVar3 & 0x1f8000) >> 10;
      *(byte *)destination = (byte)iVar1 | (byte)((int)(uVar3 & 0x3e0) >> 5);
      *(byte *)((int)destination + 1) =
           (byte)((uint)((int)(uVar3 & 0x7c000000) >> 0xf) >> 8) | (byte)((uint)iVar1 >> 8);
    }
    else {
      uVar2 = *source;
      *(char *)destination = (char)uVar2;
      *(char *)((int)destination + 1) = (char)(uVar2 >> 8);
    }
  }
  return;
}


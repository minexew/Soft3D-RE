// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000c7d38
// Existing name: ScreenBlitter_Blend75Dst25Src
// Exact native signature: void __stdcall ScreenBlitter_Blend75Dst25Src(uint16_t * destination, uint16_t * source)
// Body: 0x000c7d38..0x000c7e43
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000b5c00", "name": "Raster_InnerLoop01_FlatBlend25"}, {"address": "000b63a4", "name": "Raster_InnerLoop06_TextureBlend25"}, {"address": "000b7234", "name": "Raster_InnerLoop11_LitTextureBlend25"}, {"address": "000b8164", "name": "Raster_InnerLoop16_KeyedTextureBlend25"}, {"address": "000b9080", "name": "Raster_InnerLoop21_KeyedLitTextureBlend25"}, {"address": "000b9f24", "name": "Raster_InnerLoop26_DepthFlatBlend25"}, {"address": "000ba808", "name": "Raster_InnerLoop31_DepthTextureBlend25"}, {"address": "000bb828", "name": "Raster_InnerLoop36_DepthLitTextureBlend25"}, {"address": "000bc8e8", "name": "Raster_InnerLoop41_DepthKeyedTextureBlend25"}, {"address": "000bd994", "name": "Raster_InnerLoop46_DepthKeyedLitTextureBlend25"}, {"address": "000be95c", "name": "Raster_InnerLoop51_WriteFlatBlend25"}, {"address": "000bf264", "name": "Raster_InnerLoop56_WriteTextureBlend25"}, {"address": "000c02c0", "name": "Raster_InnerLoop61_WriteLitTextureBlend25"}, {"address": "000c13bc", "name": "Raster_InnerLoop66_WriteKeyedTextureBlend25"}, {"address": "000c24a4", "name": "Raster_InnerLoop71_WriteKeyedLitTextureBlend25"}, {"address": "000c34dc", "name": "Raster_InnerLoop76_TestWriteFlatBlend25"}, {"address": "000c3c8c", "name": "Raster_InnerLoop81_TestWriteTextureBlend25"}, {"address": "000c4b90", "name": "Raster_InnerLoop86_TestWriteLitTextureBlend25"}, {"address": "000c5d18", "name": "Raster_InnerLoop91_TestWriteKeyedTextureBlend25"}, {"address": "000c6e8c", "name": "Raster_InnerLoop96_TestWriteKeyedLitTextureBlend25"}, {"address": "000d3ad4", "name": "ScreenBlitter_FillBlend75Dst25Src"}, {"address": "000d1d48", "name": "ScreenBlitter_ScaledBlend75Dst25Src"}, {"address": "000d2b78", "name": "ScreenBlitter_ScaledBlend75Dst25SrcKey"}, {"address": "000d04f0", "name": "ScreenBlitter_UnscaledBlend75Dst25Src"}, {"address": "000d105c", "name": "ScreenBlitter_UnscaledBlend75Dst25SrcKey"}]
// callees: []
// refs: []


// Mode3 mutates destination: ((dst&0xf7de)>>1)+((dst&0xe79c)>>2)+((src&0xe79c)>>2), truncated to 16
// bits. Pointer arguments, not a scalar return. Native Unicorn cases match.

void ScreenBlitter_Blend75Dst25Src(uint16_t *destination,uint16_t *source)

{
  int iVar1;
  
  iVar1 = ((int)(*destination & 0xfffff7de) >> 1) + ((int)(*destination & 0xffffe79c) >> 2) +
          ((int)(*source & 0xffffe79c) >> 2);
  *(char *)destination = (char)iVar1;
  *(char *)((int)destination + 1) = (char)((uint)iVar1 >> 8);
  return;
}


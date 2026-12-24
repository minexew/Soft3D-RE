// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000c7f18
// Existing name: ScreenBlitter_Blend25Dst75Src
// Exact native signature: void __stdcall ScreenBlitter_Blend25Dst75Src(uint16_t * destination, uint16_t * source)
// Body: 0x000c7f18..0x000c8023
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000b5f30", "name": "Raster_InnerLoop03_FlatBlend75"}, {"address": "000b694c", "name": "Raster_InnerLoop08_TextureBlend75"}, {"address": "000b7834", "name": "Raster_InnerLoop13_LitTextureBlend75"}, {"address": "000b8744", "name": "Raster_InnerLoop18_KeyedTextureBlend75"}, {"address": "000b96b8", "name": "Raster_InnerLoop23_KeyedLitTextureBlend75"}, {"address": "000ba2f4", "name": "Raster_InnerLoop28_DepthFlatBlend75"}, {"address": "000bae50", "name": "Raster_InnerLoop33_DepthTextureBlend75"}, {"address": "000bbec8", "name": "Raster_InnerLoop38_DepthLitTextureBlend75"}, {"address": "000bcf68", "name": "Raster_InnerLoop43_DepthKeyedTextureBlend75"}, {"address": "000be06c", "name": "Raster_InnerLoop48_DepthKeyedLitTextureBlend75"}, {"address": "000bed54", "name": "Raster_InnerLoop53_WriteFlatBlend75"}, {"address": "000bf8d4", "name": "Raster_InnerLoop58_WriteTextureBlend75"}, {"address": "000c0988", "name": "Raster_InnerLoop63_WriteLitTextureBlend75"}, {"address": "000c1a64", "name": "Raster_InnerLoop68_WriteKeyedTextureBlend75"}, {"address": "000c2ba4", "name": "Raster_InnerLoop73_WriteKeyedLitTextureBlend75"}, {"address": "000c390c", "name": "Raster_InnerLoop78_TestWriteFlatBlend75"}, {"address": "000c4334", "name": "Raster_InnerLoop83_TestWriteTextureBlend75"}, {"address": "000c5290", "name": "Raster_InnerLoop88_TestWriteLitTextureBlend75"}, {"address": "000c63f8", "name": "Raster_InnerLoop93_TestWriteKeyedTextureBlend75"}, {"address": "000c75c4", "name": "Raster_InnerLoop98_TestWriteKeyedLitTextureBlend75"}, {"address": "000d3d04", "name": "ScreenBlitter_FillBlend25Dst75Src"}, {"address": "000d2200", "name": "ScreenBlitter_ScaledBlend25Dst75Src"}, {"address": "000d3058", "name": "ScreenBlitter_ScaledBlend25Dst75SrcKey"}, {"address": "000d08a8", "name": "ScreenBlitter_UnscaledBlend25Dst75Src"}, {"address": "000d1464", "name": "ScreenBlitter_UnscaledBlend25Dst75SrcKey"}]
// callees: []
// refs: []


// Mode5 mutates destination: ((dst&0xe79c)>>2)+((src&0xf7de)>>1)+((src&0xe79c)>>2), truncated to 16
// bits. Pointer arguments, not a scalar return. Native Unicorn cases match.

void ScreenBlitter_Blend25Dst75Src(uint16_t *destination,uint16_t *source)

{
  int iVar1;
  
  iVar1 = ((int)(*destination & 0xffffe79c) >> 2) + ((int)(*source & 0xfffff7de) >> 1) +
          ((int)(*source & 0xffffe79c) >> 2);
  *(char *)destination = (char)iVar1;
  *(char *)((int)destination + 1) = (char)((uint)iVar1 >> 8);
  return;
}


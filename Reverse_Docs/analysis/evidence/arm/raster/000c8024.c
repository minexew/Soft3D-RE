// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000c8024
// Existing name: Texture_GetPaletteEntry
// Exact native signature: undefined2 __stdcall Texture_GetPaletteEntry(int param_1, int param_2, uint param_3)
// Body: 0x000c8024..0x000c80bb
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00105f5c", "name": "Bsp_TraverseLightmapSplat"}, {"address": "000b60c8", "name": "Raster_InnerLoop05_TextureCopy"}, {"address": "000b63a4", "name": "Raster_InnerLoop06_TextureBlend25"}, {"address": "000b6678", "name": "Raster_InnerLoop07_TextureBlend50"}, {"address": "000b694c", "name": "Raster_InnerLoop08_TextureBlend75"}, {"address": "000b6c20", "name": "Raster_InnerLoop09_TextureDetail"}, {"address": "000b6f2c", "name": "Raster_InnerLoop10_LitTextureCopy"}, {"address": "000b7234", "name": "Raster_InnerLoop11_LitTextureBlend25"}, {"address": "000b7534", "name": "Raster_InnerLoop12_LitTextureBlend50"}, {"address": "000b7834", "name": "Raster_InnerLoop13_LitTextureBlend75"}, {"address": "000b7b34", "name": "Raster_InnerLoop14_LitTextureDetail"}, {"address": "000b7e6c", "name": "Raster_InnerLoop15_KeyedTextureCopy"}, {"address": "000b8164", "name": "Raster_InnerLoop16_KeyedTextureBlend25"}, {"address": "000b8454", "name": "Raster_InnerLoop17_KeyedTextureBlend50"}, {"address": "000b8744", "name": "Raster_InnerLoop18_KeyedTextureBlend75"}, {"address": "000b8a34", "name": "Raster_InnerLoop19_KeyedTextureDetail"}, {"address": "000b8d5c", "name": "Raster_InnerLoop20_KeyedLitTextureCopy"}, {"address": "000b9080", "name": "Raster_InnerLoop21_KeyedLitTextureBlend25"}, {"address": "000b939c", "name": "Raster_InnerLoop22_KeyedLitTextureBlend50"}, {"address": "000b96b8", "name": "Raster_InnerLoop23_KeyedLitTextureBlend75"}, {"address": "000b99d4", "name": "Raster_InnerLoop24_KeyedLitTextureDetail"}, {"address": "000ba4dc", "name": "Raster_InnerLoop30_DepthTextureCopy"}, {"address": "000ba808", "name": "Raster_InnerLoop31_DepthTextureBlend25"}, {"address": "000bab2c", "name": "Raster_InnerLoop32_DepthTextureBlend50"}, {"address": "000bae50", "name": "Raster_InnerLoop33_DepthTextureBlend75"}, {"address": "000bb174", "name": "Raster_InnerLoop34_DepthTextureDetail"}, {"address": "000bb4d0", "name": "Raster_InnerLoop35_DepthLitTextureCopy"}, {"address": "000bb828", "name": "Raster_InnerLoop36_DepthLitTextureBlend25"}, {"address": "000bbb78", "name": "Raster_InnerLoop37_DepthLitTextureBlend50"}, {"address": "000bbec8", "name": "Raster_InnerLoop38_DepthLitTextureBlend75"}, {"address": "000bc218", "name": "Raster_InnerLoop39_DepthLitTextureDetail"}, {"address": "000bc5a0", "name": "Raster_InnerLoop40_DepthKeyedTextureCopy"}, {"address": "000bc8e8", "name": "Raster_InnerLoop41_DepthKeyedTextureBlend25"}, {"address": "000bcc28", "name": "Raster_InnerLoop42_DepthKeyedTextureBlend50"}, {"address": "000bcf68", "name": "Raster_InnerLoop43_DepthKeyedTextureBlend75"}, {"address": "000bd2a8", "name": "Raster_InnerLoop44_DepthKeyedTextureDetail"}, {"address": "000bd620", "name": "Raster_InnerLoop45_DepthKeyedLitTextureCopy"}, {"address": "000bd994", "name": "Raster_InnerLoop46_DepthKeyedLitTextureBlend25"}, {"address": "000bdd00", "name": "Raster_InnerLoop47_DepthKeyedLitTextureBlend50"}, {"address": "000be06c", "name": "Raster_InnerLoop48_DepthKeyedLitTextureBlend75"}, {"address": "000be3d8", "name": "Raster_InnerLoop49_DepthKeyedLitTextureDetail"}, {"address": "000bef50", "name": "Raster_InnerLoop55_WriteTextureCopy"}, {"address": "000bf264", "name": "Raster_InnerLoop56_WriteTextureBlend25"}, {"address": "000bf59c", "name": "Raster_InnerLoop57_WriteTextureBlend50"}, {"address": "000bf8d4", "name": "Raster_InnerLoop58_WriteTextureBlend75"}, {"address": "000bfc0c", "name": "Raster_InnerLoop59_WriteTextureDetail"}, {"address": "000bff80", "name": "Raster_InnerLoop60_WriteLitTextureCopy"}, {"address": "000c02c0", "name": "Raster_InnerLoop61_WriteLitTextureBlend25"}, {"address": "000c0624", "name": "Raster_InnerLoop62_WriteLitTextureBlend50"}, {"address": "000c0988", "name": "Raster_InnerLoop63_WriteLitTextureBlend75"}]
// callees: [{"address": "0013a21c", "name": "memcpy"}]
// refs: ["0x0013a21c"]


undefined2 Texture_GetPaletteEntry(int param_1,int param_2,uint param_3)

{
  undefined1 local_28;
  undefined1 local_27;
  uint local_1c;
  int local_18;
  int local_14;
  
  local_1c = param_3;
  local_18 = param_2;
  local_14 = param_1;
  memcpy(&local_28,(void *)((param_2 << 5 | param_3) * 2 + *(int *)(param_1 + 0x54)),2);
  return CONCAT11(local_27,local_28);
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000b58ec
// Existing name: FixedToInt
// Exact native signature: int __stdcall FixedToInt(int * value)
// Body: 0x000b58ec..0x000b5917
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000e3f00", "name": "BlindShader_Render"}, {"address": "00104364", "name": "Bsp_GenerateLightmapTexture"}, {"address": "00103d34", "name": "Bsp_LightmapFace"}, {"address": "00105940", "name": "Bsp_SampleLightFace"}, {"address": "00105f5c", "name": "Bsp_TraverseLightmapSplat"}, {"address": "000fc8c0", "name": "Camera_Ctor"}, {"address": "000fc238", "name": "Camera_CtorDuplicate"}, {"address": "000fd138", "name": "Camera_SetProjection"}, {"address": "000ee7f8", "name": "Lensflare_Render"}, {"address": "000c93ac", "name": "Raster_ComputeEdgeStep"}, {"address": "000cc24c", "name": "Raster_RasterizePolygon"}, {"address": "000ce170", "name": "Raster_SetupEdge"}, {"address": "000b2d54", "name": "Renderer_ClipAndRasterizeTriangle"}, {"address": "000d6268", "name": "Renderer_ClipPolygonAndRasterize"}, {"address": "000b446c", "name": "Renderer_RenderSprite"}, {"address": "000cec48", "name": "Texture_PrepareScaledDraw"}]
// callees: []
// refs: []


// Convert 16.16 to signed integer with ASR 16, preserving floor behavior for negative fractions.

int FixedToInt(int *value)

{
  return *value >> 0x10;
}


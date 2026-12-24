// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x001241fc
// Existing name: Fixed_GetReciprocalTable
// Exact native signature: undefined * __stdcall Fixed_GetReciprocalTable(void)
// Body: 0x001241fc..0x0012420f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00104e14", "name": "Bsp_RasterizeLightmappedSpans"}, {"address": "000b42c0", "name": "FixedMat4_ProjectPointNormalized"}, {"address": "000cdcb8", "name": "Raster_ComputeAttributeDeltas"}, {"address": "000cdf14", "name": "Raster_ComputePolygonAttributeDeltas"}, {"address": "000d5c6c", "name": "Raster_InterpolateEdge"}, {"address": "000d5dcc", "name": "Renderer_ClipBottomEdge"}, {"address": "000d59ac", "name": "Renderer_ClipLeftEdge"}, {"address": "000d5b0c", "name": "Renderer_ClipRightEdge"}, {"address": "000d77a8", "name": "Viewport_ProjectVertex"}]
// callees: []
// refs: ["0x00124210", "0x00158080", "0x00160080<0x00124210"]


undefined * Fixed_GetReciprocalTable(void)

{
  return PTR_g_lFixedReciprocalTable_00124210;
}


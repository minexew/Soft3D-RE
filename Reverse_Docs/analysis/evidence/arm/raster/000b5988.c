// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000b5988
// Existing name: Renderer_ProjectVertex
// Exact native signature: void __stdcall Renderer_ProjectVertex(Renderer * this, RendererClipVertex * vertex)
// Body: 0x000b5988..0x000b59e7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000b2d54", "name": "Renderer_ClipAndRasterizeTriangle"}]
// callees: [{"address": "000d77a8", "name": "Viewport_ProjectVertex"}]
// refs: ["0x000b59bc", "0x000d77a8"]


void Renderer_ProjectVertex(Renderer *this,RendererClipVertex *vertex)

{
  if ((vertex->wCacheFlags & 1) == 0) {
    vertex->wCacheFlags = vertex->wCacheFlags | 1;
    Viewport_ProjectVertex((RendererViewport *)(this->aState + 0x184),vertex);
  }
  return;
}


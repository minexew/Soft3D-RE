// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000d77a8
// Existing name: Viewport_ProjectVertex
// Exact native signature: void __stdcall Viewport_ProjectVertex(RendererViewport * viewport, RendererClipVertex * vertex)
// Body: 0x000d77a8..0x000d78bf
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000b5988", "name": "Renderer_ProjectVertex"}]
// callees: [{"address": "001241fc", "name": "Fixed_GetReciprocalTable"}]
// refs: ["0x000d77f0", "0x000d77fc", "0x000d7808", "0x000d7814", "0x000d7820", "0x000d7848", "0x001241fc"]


// Project camera X/Y using reciprocal depth. RendererClipVertex.cameraZ is at +0x10; inverseDepth
// at +0x0c is a separate output field. Normal projection adds halfWidthFixed/halfHeightFixed at
// viewport +0x18/+0x1c, NOT the adjusted centers at +0x20/+0x24; there is no -0x8000 in this
// function. X/Y add +0xffff before arithmetic >>16, and Y is subtracted before rounding. Near
// clipping uses a separate clipper layout with adjusted centers. Reciprocal normalization preserves
// ARM overflow cases.

void Viewport_ProjectVertex(RendererViewport *viewport,RendererClipVertex *vertex)

{
  longlong lVar1;
  undefined *puVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  
  puVar2 = Fixed_GetReciprocalTable();
  uVar3 = vertex->nCameraZ;
  uVar4 = (uVar3 ^ (int)uVar3 >> 0x1f) - ((int)uVar3 >> 0x1f);
  iVar5 = 0;
  if ((uVar4 & 0xffff0000) == 0) {
    iVar5 = 0x10;
  }
  else {
    if ((uVar4 & 0xff000000) == 0) {
      iVar5 = 8;
      uVar4 = uVar4 * 0x100;
    }
    if ((uVar4 & 0xf0000000) == 0) {
      iVar5 = iVar5 + 4;
      uVar4 = uVar4 << 4;
    }
    if ((uVar4 & 0xc0000000) == 0) {
      iVar5 = iVar5 + 2;
      uVar4 = uVar4 << 2;
    }
    if ((uVar4 & 0x7fffffff) == 0) {
      iVar5 = iVar5 + 1;
      uVar4 = uVar4 << 1;
    }
    uVar4 = uVar4 >> 0x10;
  }
  uVar4 = *(uint *)(puVar2 + uVar4 * 4) >> (0x10U - iVar5 & 0xff);
  iVar5 = uVar4 * 0x400;
  if ((int)uVar3 < 0) {
    iVar5 = uVar4 * -0x400;
  }
  lVar1 = (longlong)vertex->nCameraX * (longlong)(viewport->nHalfWidth * (iVar5 >> 8));
  vertex->nScreenX =
       (int)(((uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10) +
             viewport->nHalfWidthFixed + 0xffff) >> 0x10;
  lVar1 = (longlong)vertex->nCameraY * (longlong)(viewport->nHalfHeight * (iVar5 >> 8));
  vertex->nScreenY =
       (int)((viewport->nHalfHeightFixed -
             ((uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10)) + 0xffff) >> 0x10;
  vertex->nInverseDepth = iVar5;
  return;
}


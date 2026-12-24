// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000b4a6c
// Existing name: Renderer_CheckTriangleWinding
// Exact native signature: uint __stdcall Renderer_CheckTriangleWinding(Renderer * this, RendererClipVertex * first, RendererClipVertex * second, RendererClipVertex * third)
// Body: 0x000b4a6c..0x000b4be7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000b2d54", "name": "Renderer_ClipAndRasterizeTriangle"}, {"address": "000d6268", "name": "Renderer_ClipPolygonAndRasterize"}]
// callees: []
// refs: ["0x000b4adc", "0x000b4b2c", "0x000b4b64", "0x000b4bac", "0x000b4bd4", "0x000b4bdc"]


// Compute signed wrapped 32-bit screen
// area=(first.y-second.y)*(first.x-third.x)-(first.y-third.y)*(first.x-second.x). Reject coincident
// vertices and zero area. Mode 1 rejects negative area; mode 2 rejects positive area; mode 0
// accepts both. The real lamp materials use mode 2; insect cards are intentional geometry.

uint Renderer_CheckTriangleWinding
               (Renderer *this,RendererClipVertex *first,RendererClipVertex *second,
               RendererClipVertex *third)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint local_28;
  
  iVar1 = first->nScreenX - second->nScreenX;
  iVar2 = first->nScreenY - second->nScreenY;
  if (iVar1 == 0 && iVar2 == 0) {
    local_28 = 1;
  }
  else {
    iVar3 = first->nScreenX - third->nScreenX;
    iVar4 = first->nScreenY - third->nScreenY;
    if (iVar3 == 0 && iVar4 == 0) {
      local_28 = 1;
    }
    else {
      local_28 = iVar2 * iVar3 - iVar4 * iVar1;
      if (local_28 == 0) {
        local_28 = 1;
      }
      else {
        *(uint *)(this->pRaster + 500) = local_28;
        if (*(int *)(this->aState + 0x1a320) == 2) {
          local_28 = (uint)(0 < (int)local_28);
        }
        else if (*(int *)(this->aState + 0x1a320) == 1) {
          local_28 = local_28 >> 0x1f;
        }
        else {
          local_28 = 0;
        }
      }
    }
  }
  return local_28;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000ca29c
// Existing name: Raster_PrepareTriangle
// Exact native signature: void __stdcall Raster_PrepareTriangle(Raster * this, char recomputeArea)
// Body: 0x000ca29c..0x000ca5fb
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000b2d54", "name": "Renderer_ClipAndRasterizeTriangle"}, {"address": "000d6268", "name": "Renderer_ClipPolygonAndRasterize"}]
// callees: [{"address": "000ca800", "name": "Raster_RasterizeTriangle"}, {"address": "000ca600", "name": "Raster_SelectEdgeOrder"}]
// refs: ["0x00000000<0x0015b654", "0x000b5a5c<0x0015b650", "0x000ca34c", "0x000ca36c", "0x000ca38c", "0x000ca3b8", "0x000ca3dc", "0x000ca424", "0x000ca448", "0x000ca470", "0x000ca498", "0x000ca4c0", "0x000ca4e4", "0x000ca564", "0x000ca5ac", "0x000ca5e4", "0x000ca5fc", "0x000ca600", "0x000ca800", "0x00153650", "0x00153654", "0x0015b650<0x000ca5fc", "0x0015b654"]


// Prepare triangle and select one of 100 scanline bodies. Texture-enable byte +0x1e4d is
// independent of the texture pointer. A nonnull detail pointer +0x1a78 adds selector 4 and bypasses
// the ordinary blend field. Native table slots 4, 29, 54 and 79 are flat 50/50 aliases (0xb5d98,
// 0xba10c, 0xbeb58, 0xc36f4): flat geometry does not sample detail, but it still blends 50/50.

void Raster_PrepareTriangle(Raster *this,char recomputeArea)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int local_20;
  
  *(int *)(this->aBase + 0x10) =
       *(int *)(this->aBase + 0x10) + *(int *)(this->aRemainingState + 0x3cc);
  *(int *)(this->aBase + 0x28) =
       *(int *)(this->aBase + 0x28) + *(int *)(this->aRemainingState + 0x3cc);
  *(int *)(this->aBase + 0x40) =
       *(int *)(this->aBase + 0x40) + *(int *)(this->aRemainingState + 0x3cc);
  if (*(int *)(this->aBase + 0x1c) < 0x200) {
    *(undefined4 *)(this->aBase + 0x1c) = 0x200;
  }
  if (*(int *)(this->aBase + 0x34) < 0x200) {
    *(undefined4 *)(this->aBase + 0x34) = 0x200;
  }
  if (*(int *)(this->aBase + 0x4c) < 0x200) {
    *(undefined4 *)(this->aBase + 0x4c) = 0x200;
  }
  local_20 = 0;
  if (this->aRemainingState[0x3bf] != '\0') {
    local_20 = 0x32;
  }
  if (this->aRemainingState[0x3be] != '\0') {
    local_20 = local_20 + 0x19;
  }
  if (this->aRemainingState[0x3c1] != '\0') {
    iVar2 = local_20 + 5;
    if (this->aRemainingState[0x3c2] != '\0') {
      iVar2 = local_20 + 0xf;
    }
    local_20 = iVar2;
    if (this->aRemainingState[0x3c0] != '\0') {
      local_20 = local_20 + 5;
    }
  }
  if (this->pDetailTexture == (void *)0x0) {
    if (*(int *)(this->aRemainingState + 0x3c8) == 1) {
      local_20 = local_20 + 1;
    }
    else if (*(int *)(this->aRemainingState + 0x3c8) == 2) {
      local_20 = local_20 + 2;
    }
    else if (*(int *)(this->aRemainingState + 0x3c8) == 3) {
      local_20 = local_20 + 3;
    }
  }
  else {
    local_20 = local_20 + 4;
  }
  uVar1 = *(undefined4 *)((int)(PTR_PTR_000ca5fc + local_20 * 8) + 4);
  *(undefined4 *)(this->aRemainingState + 0x3d0) = *(undefined4 *)(PTR_PTR_000ca5fc + local_20 * 8);
  *(undefined4 *)(this->aRemainingState + 0x3d4) = uVar1;
  if (recomputeArea != '\0') {
    iVar2 = *(int *)(this->aBase + 8) - *(int *)(this->aBase + 0x20);
    iVar3 = *(int *)(this->aBase + 0xc) - *(int *)(this->aBase + 0x24);
    if (iVar2 == 0 && iVar3 == 0) {
      return;
    }
    iVar4 = *(int *)(this->aBase + 8) - *(int *)(this->aBase + 0x38);
    iVar5 = *(int *)(this->aBase + 0xc) - *(int *)(this->aBase + 0x3c);
    if (iVar4 == 0 && iVar5 == 0) {
      return;
    }
    *(int *)(this->aBase + 500) = iVar3 * iVar4 - iVar2 * iVar5;
    if (*(int *)(this->aBase + 500) == 0) {
      return;
    }
  }
  Raster_SelectEdgeOrder(this);
  Raster_RasterizeTriangle(this);
  return;
}


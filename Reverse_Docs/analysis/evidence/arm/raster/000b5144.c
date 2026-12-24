// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000b5144
// Existing name: Renderer_PrepareDrawState
// Exact native signature: void __stdcall Renderer_PrepareDrawState(Renderer * this)
// Body: 0x000b5144..0x000b548f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000b1404", "name": "Renderer_DrawIndexed"}, {"address": "000b1c38", "name": "Renderer_DrawIndexedTextured"}, {"address": "000b106c", "name": "Renderer_DrawSequential"}]
// callees: [{"address": "000111e4", "name": "FixedAdd"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00022184", "name": "Matrix4_Copy"}, {"address": "0011cc90", "name": "Matrix4_Invert3x3"}, {"address": "0011ac98", "name": "Matrix4_Multiply"}, {"address": "000b5490", "name": "Plane_SetFromPointNormal"}, {"address": "000b5514", "name": "Plane_SetNormalDistance"}]
// refs: ["0x00010d60", "0x000111e4", "0x00022184", "0x000b51e4", "0x000b5260", "0x000b52e4", "0x000b5324", "0x000b5358", "0x000b53bc", "0x000b5400", "0x000b5430", "0x000b5488", "0x000b5490", "0x000b5514", "0x0011ac98", "0x0011cc90"]


// Prepare draw state and lighting. Renderer+0x1a373 texture-enable is set only when vertex-format
// bit 4 (UV) is present and Renderer+0x2e8 texture is nonnull; the texture pointer alone is
// insufficient. Renderer+0x1a372 shading is vertex-color bit 8 or the computed normal-lighting
// condition. When no palette is active, compute model*viewProjection from Renderer+0x14 and +0x114
// into +0x154. Queue-depth sorting separately uses unprojected view.

void Renderer_PrepareDrawState(Renderer *this)

{
  undefined1 local_81;
  undefined1 local_75;
  undefined1 local_69;
  int local_60;
  undefined4 local_5c;
  Matrix4 MStack_58;
  Renderer *local_14;
  
  local_69 = 0;
  if (((((*(uint *)(this->aState + 0x2d4) >> 3 ^ 1) & 1) != 0) &&
      ((*(uint *)(this->aState + 0x2d4) >> 1 & 1) != 0)) && (this->aState[0x1a324] != '\0')) {
    local_69 = 1;
  }
  this->aState[0x1a361] = local_69;
  local_75 = 0;
  if (((*(uint *)(this->aState + 0x2d4) >> 3 & 1) != 0) || (this->aState[0x1a361] != '\0')) {
    local_75 = 1;
  }
  this->aState[0x1a362] = local_75;
  local_81 = 0;
  if (((*(uint *)(this->aState + 0x2d4) >> 2 & 1) != 0) && (this->pTexture != (void *)0x0)) {
    local_81 = 1;
  }
  this->aState[0x1a363] = local_81;
  local_14 = this;
  if ((((*(uint *)(this->aState + 0x2d4) >> 4 ^ 1) & 1) != 0) ||
     (*(int *)(this->aState + 0x2d8) == 0)) {
    Matrix4_Multiply(&MStack_58,(Matrix4 *)(this->aState + 4),(Matrix4 *)(this->aState + 0x104));
    Matrix4_Copy((Matrix4 *)(local_14->aState + 0x144),&MStack_58);
  }
  if (local_14->aState[0x1a361] != '\0') {
    if (local_14->aState[0x1a325] == '\0') {
      if (local_14->aState[0x1a310] != '\0') {
        Matrix4_Invert3x3((Matrix4 *)(local_14->aState + 0x44),(Matrix4 *)(local_14->aState + 4));
        local_14->aState[0x1a310] = 0;
      }
      Plane_SetFromPointNormal
                ((Vec3 *)(local_14->aState + 0x1a328),(int *)(local_14->aState + 0x44),
                 *(int *)(local_14->aState + 0x1a348));
    }
    else {
      Plane_SetNormalDistance
                ((undefined4 *)(local_14->aState + 0x1a328),*(int *)(local_14->aState + 0x1a348));
    }
    local_60 = FixedAdd((int *)(local_14->aState + 0x1a350),(int *)(local_14->aState + 0x1a354));
    local_5c = FixedAdd(&local_60,(int *)(local_14->aState + 0x1a34c));
    Fixed_Copy((undefined4 *)(local_14->aState + 0x1a358),&local_5c);
  }
  return;
}


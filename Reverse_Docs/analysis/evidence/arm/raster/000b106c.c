// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000b106c
// Existing name: Renderer_DrawSequential
// Exact native signature: void __stdcall Renderer_DrawSequential(Renderer * this, int primitiveType, int firstVertex, int primitiveCount)
// Body: 0x000b106c..0x000b13f3
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "001127c8", "name": "BillboardGroup_Render"}, {"address": "000f1328", "name": "FakeShadow_Render"}, {"address": "00037df4", "name": "GunFire_Render"}]
// callees: [{"address": "0000f298", "name": "NullLog"}, {"address": "000b2d54", "name": "Renderer_ClipAndRasterizeTriangle"}, {"address": "000b5144", "name": "Renderer_PrepareDrawState"}, {"address": "000b20d4", "name": "Renderer_TransformVertex"}, {"address": "000b5584", "name": "VertexBuffer_GetFormat"}, {"address": "0003e0c0", "name": "VertexBuffer_GetVertex"}]
// refs: ["0x00000014<0x001534b0", "0x0000f298", "0x0003e0c0", "0x000b10b4", "0x000b10e4", "0x000b10fc", "0x000b1114", "0x000b1140", "0x000b114c", "0x000b1154", "0x000b11c4", "0x000b11ec", "0x000b12b8", "0x000b1360", "0x000b139c", "0x000b13d4", "0x000b13ec", "0x000b13f4", "0x000b13f8", "0x000b13fc", "0x000b1400", "0x000b20d4", "0x000b2d54", "0x000b5144", "0x000b5584", "0x001534b0", "0x001534e0", "0x00153520", "0x00153558", "0x0015b4b0<0x000b13f4", "0x0015b4e0<0x000b13f8", "0x0015b520<0x000b13fc", "0x0015b558<0x000b1400"]


void Renderer_DrawSequential(Renderer *this,int primitiveType,int firstVertex,int primitiveCount)

{
  bool bVar1;
  uint uVar2;
  int *source;
  int iVar3;
  int local_3c;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  
  uVar2 = VertexBuffer_GetFormat(*(SojVertices **)(this->aState + 0x2ec));
  *(uint *)(this->aState + 0x2d4) = uVar2;
  if (primitiveCount == 0) {
    NullLog((wchar16 *)PTR_u_primitive_count_is_0__000b13f4);
  }
  if (((primitiveType != 4) && (primitiveType != 5)) && (primitiveType != 6)) {
    NullLog((wchar16 *)PTR_u_unsupported_primitive_type__d__000b13f8,primitiveType);
  }
  if (*(int *)(this->aState + 0x2d4) < 1) {
    NullLog((wchar16 *)PTR_u_vertex_format_is_invalid__000b13fc);
  }
  if (*(int *)(this->aState + 0x2ec) == 0) {
    NullLog((wchar16 *)PTR_u_vertex_buffer_is_not_set__000b1400);
  }
  Renderer_PrepareDrawState(this);
  if (primitiveType == 4) {
    local_2c = primitiveCount * 3;
  }
  else {
    local_2c = primitiveCount + 2;
  }
  local_3c = firstVertex;
  while (local_2c != 0) {
    source = VertexBuffer_GetVertex(*(SojVertices **)(this->aState + 0x2ec),local_3c);
    iVar3 = local_3c * 0x34;
    local_3c = local_3c + 1;
    Renderer_TransformVertex(this,source,(RendererClipVertex *)(this->aState + iVar3 + 0x304));
    local_2c = local_2c + -1;
  }
  local_30 = firstVertex + 1;
  local_34 = firstVertex + 2;
  bVar1 = false;
  local_2c = firstVertex;
  local_28 = primitiveCount;
  while (iVar3 = local_28 + -1, local_28 != 0) {
    if (bVar1) {
      *(undefined1 **)(this->aState + 0x1a304) = this->aState + local_2c * 0x34 + 0x304;
      *(undefined1 **)(this->aState + 0x1a308) = this->aState + local_34 * 0x34 + 0x304;
      *(undefined1 **)(this->aState + 0x1a30c) = this->aState + local_30 * 0x34 + 0x304;
    }
    else {
      *(undefined1 **)(this->aState + 0x1a304) = this->aState + local_2c * 0x34 + 0x304;
      *(undefined1 **)(this->aState + 0x1a308) = this->aState + local_30 * 0x34 + 0x304;
      *(undefined1 **)(this->aState + 0x1a30c) = this->aState + local_34 * 0x34 + 0x304;
    }
    Renderer_ClipAndRasterizeTriangle(this);
    local_28 = iVar3;
    if (primitiveType == 4) {
      local_2c = local_2c + 3;
      local_30 = local_30 + 3;
      local_34 = local_34 + 3;
    }
    else if (primitiveType == 5) {
      bVar1 = (bool)(bVar1 ^ 1);
      local_2c = local_30;
      local_30 = local_34;
      local_34 = local_34 + 1;
    }
    else {
      local_30 = local_34;
      local_34 = local_34 + 1;
    }
  }
  return;
}


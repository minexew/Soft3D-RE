// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000b1404
// Existing name: Renderer_DrawIndexed
// Exact native signature: void __stdcall Renderer_DrawIndexed(Renderer * this, int primitiveType, int firstIndex, int primitiveCount, int firstVertex)
// Body: 0x000b1404..0x000b17bf
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000eaf94", "name": "Object_RenderNormal"}, {"address": "000ebad4", "name": "Object_RenderWireframe"}]
// callees: [{"address": "000b55ac", "name": "IndexBuffer_GetIndex"}, {"address": "0000f298", "name": "NullLog"}, {"address": "000b2d54", "name": "Renderer_ClipAndRasterizeTriangle"}, {"address": "000b5144", "name": "Renderer_PrepareDrawState"}, {"address": "000b20d4", "name": "Renderer_TransformVertex"}, {"address": "000b5584", "name": "VertexBuffer_GetFormat"}, {"address": "0003e0c0", "name": "VertexBuffer_GetVertex"}, {"address": "000b55e8", "name": "VertexBuffer_GetVertexCount"}]
// refs: ["0x00000014<0x001534b0", "0x0000f298", "0x0003e0c0", "0x000b144c", "0x000b147c", "0x000b1494", "0x000b14ac", "0x000b14c4", "0x000b14e4", "0x000b1554", "0x000b157c", "0x000b1684", "0x000b172c", "0x000b1768", "0x000b17a0", "0x000b17b8", "0x000b17c0", "0x000b17c4", "0x000b17c8", "0x000b17cc", "0x000b17d0", "0x000b20d4", "0x000b2d54", "0x000b5144", "0x000b5584", "0x000b55ac", "0x000b55e8", "0x001534b0", "0x001534e0", "0x00153520", "0x00153558", "0x00153590", "0x0015b4b0<0x000b17c0", "0x0015b4e0<0x000b17c4", "0x0015b520<0x000b17c8", "0x0015b558<0x000b17cc", "0x0015b590<0x000b17d0"]


void Renderer_DrawIndexed
               (Renderer *this,int primitiveType,int firstIndex,int primitiveCount,int firstVertex)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  uint uVar5;
  int *source;
  int iVar6;
  int local_48;
  int local_34;
  int local_30;
  uint local_2c;
  int local_28;
  
  uVar5 = VertexBuffer_GetFormat(*(SojVertices **)(this->aState + 0x2ec));
  *(uint *)(this->aState + 0x2d4) = uVar5;
  if (primitiveCount == 0) {
    NullLog((wchar16 *)PTR_u_primitive_count_is_0__000b17c0);
  }
  if (((primitiveType != 4) && (primitiveType != 5)) && (primitiveType != 6)) {
    NullLog((wchar16 *)PTR_u_unsupported_primitive_type__d__000b17c4,primitiveType);
  }
  if (*(int *)(this->aState + 0x2d4) < 1) {
    NullLog((wchar16 *)PTR_u_vertex_format_is_invalid__000b17c8);
  }
  if (*(int *)(this->aState + 0x2ec) == 0) {
    NullLog((wchar16 *)PTR_u_vertex_buffer_is_not_set__000b17cc);
  }
  if (*(int *)(this->aState + 0x2f0) == 0) {
    NullLog((wchar16 *)PTR_u_index_buffer_is_not_set__000b17d0);
  }
  Renderer_PrepareDrawState(this);
  local_2c = VertexBuffer_GetVertexCount(*(SojVertices **)(this->aState + 0x2ec));
  local_48 = firstVertex;
  while (local_2c != 0) {
    source = VertexBuffer_GetVertex(*(SojVertices **)(this->aState + 0x2ec),local_48);
    iVar6 = local_48 * 0x34;
    local_48 = local_48 + 1;
    Renderer_TransformVertex(this,source,(RendererClipVertex *)(this->aState + iVar6 + 0x304));
    local_2c = local_2c - 1;
  }
  local_30 = firstIndex + 1;
  local_34 = firstIndex + 2;
  bVar1 = false;
  local_2c = firstIndex;
  local_28 = primitiveCount;
  while (iVar6 = local_28 + -1, local_28 != 0) {
    uVar2 = IndexBuffer_GetIndex(*(SojIndices **)(this->aState + 0x2f0),local_2c);
    uVar3 = IndexBuffer_GetIndex(*(SojIndices **)(this->aState + 0x2f0),local_30);
    uVar4 = IndexBuffer_GetIndex(*(SojIndices **)(this->aState + 0x2f0),local_34);
    if (bVar1) {
      *(undefined1 **)(this->aState + 0x1a304) = this->aState + (uint)uVar2 * 0x34 + 0x304;
      *(undefined1 **)(this->aState + 0x1a308) = this->aState + (uint)uVar4 * 0x34 + 0x304;
      *(undefined1 **)(this->aState + 0x1a30c) = this->aState + (uint)uVar3 * 0x34 + 0x304;
    }
    else {
      *(undefined1 **)(this->aState + 0x1a304) = this->aState + (uint)uVar2 * 0x34 + 0x304;
      *(undefined1 **)(this->aState + 0x1a308) = this->aState + (uint)uVar3 * 0x34 + 0x304;
      *(undefined1 **)(this->aState + 0x1a30c) = this->aState + (uint)uVar4 * 0x34 + 0x304;
    }
    Renderer_ClipAndRasterizeTriangle(this);
    local_28 = iVar6;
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


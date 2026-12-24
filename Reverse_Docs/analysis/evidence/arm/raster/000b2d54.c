// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000b2d54
// Existing name: Renderer_ClipAndRasterizeTriangle
// Exact native signature: void __stdcall Renderer_ClipAndRasterizeTriangle(Renderer * this)
// Body: 0x000b2d54..0x000b355f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000b1404", "name": "Renderer_DrawIndexed"}, {"address": "000b1c38", "name": "Renderer_DrawIndexedTextured"}, {"address": "000b106c", "name": "Renderer_DrawSequential"}]
// callees: [{"address": "000b58ec", "name": "FixedToInt"}, {"address": "000ca29c", "name": "Raster_PrepareTriangle"}, {"address": "000b5950", "name": "Raster_SetShadingEnabled"}, {"address": "000b5918", "name": "Raster_SetTextureEnabled"}, {"address": "000b4a6c", "name": "Renderer_CheckTriangleWinding"}, {"address": "000d6268", "name": "Renderer_ClipPolygonAndRasterize"}, {"address": "000b4be8", "name": "Renderer_ComputeVertexLighting"}, {"address": "000b5988", "name": "Renderer_ProjectVertex"}, {"address": "000b57dc", "name": "Renderer_UpdateScreenClipFlags"}]
// refs: ["0x000b2e54", "0x000b2f44", "0x000b2fa8", "0x000b32f8", "0x000b3350", "0x000b3358", "0x000b33a8", "0x000b33b0", "0x000b3400", "0x000b3408", "0x000b3458", "0x000b34bc", "0x000b3558", "0x000b4a6c", "0x000b4be8", "0x000b57dc", "0x000b58ec", "0x000b5918", "0x000b5950", "0x000b5988", "0x000ca29c", "0x000d6268"]


// Clip/render one triangle. First reject clip flag 0x40 on any vertex (invalid stream palette
// index), then shared clip flags and any far vertex. With no near clipping, project original
// vertices and check original winding before screen clipping. With near clipping, defer winding to
// the first near-clipped triangle. Do not independently cull later screen-clipped fan triangles.

void Renderer_ClipAndRasterizeTriangle(Renderer *this)

{
  uint uVar1;
  int iVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  int iVar6;
  bool bVar7;
  bool bVar8;
  bool bVar9;
  
  if ((((*(ushort *)(*(int *)(this->aState + 0x1a304) + 2) >> 6 & 1) == 0) &&
      ((*(ushort *)(*(int *)(this->aState + 0x1a308) + 2) >> 6 & 1) == 0)) &&
     ((*(ushort *)(*(int *)(this->aState + 0x1a30c) + 2) >> 6 & 1) == 0)) {
    uVar3 = *(ushort *)(*(int *)(this->aState + 0x1a304) + 2) & 0xffbf;
    uVar4 = *(ushort *)(*(int *)(this->aState + 0x1a308) + 2) & 0xffbf;
    uVar5 = *(ushort *)(*(int *)(this->aState + 0x1a30c) + 2) & 0xffbf;
    if ((((uVar3 & uVar4 & uVar5) == 0) && ((uVar3 >> 5 & 1) == 0)) &&
       (((uVar4 >> 5 & 1) == 0 && ((uVar5 >> 5 & 1) == 0)))) {
      if ((uVar3 == 0 && uVar4 == 0) && uVar5 == 0) {
        Renderer_ProjectVertex(this,*(RendererClipVertex **)(this->aState + 0x1a304));
        Renderer_ProjectVertex(this,*(RendererClipVertex **)(this->aState + 0x1a308));
        Renderer_ProjectVertex(this,*(RendererClipVertex **)(this->aState + 0x1a30c));
        uVar1 = Renderer_CheckTriangleWinding
                          (this,*(RendererClipVertex **)(this->aState + 0x1a304),
                           *(RendererClipVertex **)(this->aState + 0x1a308),
                           *(RendererClipVertex **)(this->aState + 0x1a30c));
        if (uVar1 == 0) {
          if (this->aState[0x1a361] != '\0') {
            Renderer_ComputeVertexLighting(this,*(void **)(this->aState + 0x1a304));
            Renderer_ComputeVertexLighting(this,*(void **)(this->aState + 0x1a308));
            Renderer_ComputeVertexLighting(this,*(void **)(this->aState + 0x1a30c));
          }
          Raster_SetShadingEnabled(this->pRaster,this->aState[0x1a362]);
          Raster_SetTextureEnabled((Raster *)this->pRaster,this->aState[0x1a363]);
          *(undefined4 *)(this->pRaster + 8) =
               *(undefined4 *)(*(int *)(this->aState + 0x1a304) + 0x14);
          *(undefined4 *)(this->pRaster + 0xc) =
               *(undefined4 *)(*(int *)(this->aState + 0x1a304) + 0x18);
          *(undefined4 *)(this->pRaster + 0x10) =
               *(undefined4 *)(*(int *)(this->aState + 0x1a304) + 0xc);
          *(undefined4 *)(this->pRaster + 0x14) =
               *(undefined4 *)(*(int *)(this->aState + 0x1a304) + 0x28);
          *(undefined4 *)(this->pRaster + 0x18) =
               *(undefined4 *)(*(int *)(this->aState + 0x1a304) + 0x2c);
          iVar6 = this->pRaster;
          iVar2 = FixedToInt((int *)(*(int *)(this->aState + 0x1a304) + 0x30));
          *(int *)(iVar6 + 0x1c) = iVar2;
          *(undefined4 *)(this->pRaster + 0x20) =
               *(undefined4 *)(*(int *)(this->aState + 0x1a308) + 0x14);
          *(undefined4 *)(this->pRaster + 0x24) =
               *(undefined4 *)(*(int *)(this->aState + 0x1a308) + 0x18);
          *(undefined4 *)(this->pRaster + 0x28) =
               *(undefined4 *)(*(int *)(this->aState + 0x1a308) + 0xc);
          *(undefined4 *)(this->pRaster + 0x2c) =
               *(undefined4 *)(*(int *)(this->aState + 0x1a308) + 0x28);
          *(undefined4 *)(this->pRaster + 0x30) =
               *(undefined4 *)(*(int *)(this->aState + 0x1a308) + 0x2c);
          iVar6 = this->pRaster;
          iVar2 = FixedToInt((int *)(*(int *)(this->aState + 0x1a308) + 0x30));
          *(int *)(iVar6 + 0x34) = iVar2;
          *(undefined4 *)(this->pRaster + 0x38) =
               *(undefined4 *)(*(int *)(this->aState + 0x1a30c) + 0x14);
          *(undefined4 *)(this->pRaster + 0x3c) =
               *(undefined4 *)(*(int *)(this->aState + 0x1a30c) + 0x18);
          *(undefined4 *)(this->pRaster + 0x40) =
               *(undefined4 *)(*(int *)(this->aState + 0x1a30c) + 0xc);
          *(undefined4 *)(this->pRaster + 0x44) =
               *(undefined4 *)(*(int *)(this->aState + 0x1a30c) + 0x28);
          *(undefined4 *)(this->pRaster + 0x48) =
               *(undefined4 *)(*(int *)(this->aState + 0x1a30c) + 0x2c);
          iVar6 = this->pRaster;
          iVar2 = FixedToInt((int *)(*(int *)(this->aState + 0x1a30c) + 0x30));
          *(int *)(iVar6 + 0x4c) = iVar2;
          Raster_PrepareTriangle((Raster *)this->pRaster,'\0');
        }
      }
      else {
        bVar7 = ((uVar3 >> 4 ^ 1) & 1) != 0;
        if (bVar7) {
          Renderer_ProjectVertex(this,*(RendererClipVertex **)(this->aState + 0x1a304));
          Renderer_UpdateScreenClipFlags(this,*(RendererClipVertex **)(this->aState + 0x1a304));
        }
        bVar8 = ((uVar4 >> 4 ^ 1) & 1) == 0;
        if (!bVar8) {
          Renderer_ProjectVertex(this,*(RendererClipVertex **)(this->aState + 0x1a308));
          Renderer_UpdateScreenClipFlags(this,*(RendererClipVertex **)(this->aState + 0x1a308));
        }
        bVar9 = ((uVar5 >> 4 ^ 1) & 1) == 0;
        if (!bVar9) {
          Renderer_ProjectVertex(this,*(RendererClipVertex **)(this->aState + 0x1a30c));
          Renderer_UpdateScreenClipFlags(this,*(RendererClipVertex **)(this->aState + 0x1a30c));
        }
        if ((bVar9 || (bVar8 || !bVar7)) ||
           (uVar1 = Renderer_CheckTriangleWinding
                              (this,*(RendererClipVertex **)(this->aState + 0x1a304),
                               *(RendererClipVertex **)(this->aState + 0x1a308),
                               *(RendererClipVertex **)(this->aState + 0x1a30c)), uVar1 == 0)) {
          if (this->aState[0x1a361] != '\0') {
            Renderer_ComputeVertexLighting(this,*(void **)(this->aState + 0x1a304));
            Renderer_ComputeVertexLighting(this,*(void **)(this->aState + 0x1a308));
            Renderer_ComputeVertexLighting(this,*(void **)(this->aState + 0x1a30c));
          }
          Raster_SetShadingEnabled(this->pRaster,this->aState[0x1a362]);
          Raster_SetTextureEnabled((Raster *)this->pRaster,this->aState[0x1a363]);
          Renderer_ClipPolygonAndRasterize
                    (this->pFunctionSelector,*(undefined2 **)(this->aState + 0x1a304),
                     *(undefined2 **)(this->aState + 0x1a308),
                     *(undefined2 **)(this->aState + 0x1a30c));
        }
      }
    }
  }
  return;
}


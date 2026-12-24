// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000b0454
// Existing name: Renderer_ctor
// Exact native signature: Renderer * __stdcall Renderer_ctor(Renderer * this, void * screenDescriptor)
// Body: 0x000b0454..0x000b0acb
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000f1584", "name": "S3dEngine_ctor"}]
// callees: [{"address": "000b508c", "name": "ClipPlaneArray_Ctor"}, {"address": "000b4fb8", "name": "ClipVertex_Ctor"}, {"address": "00013860", "name": "FixedVec3_Zero"}, {"address": "00011750", "name": "FixedVec3_ZeroDuplicate"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "00011348", "name": "Fixed_Zero"}, {"address": "00031af8", "name": "LightParameters_Reset"}, {"address": "00022184", "name": "Matrix4_Copy"}, {"address": "0011b110", "name": "Matrix4_Identity"}, {"address": "0011ac98", "name": "Matrix4_Multiply"}, {"address": "001223ac", "name": "Matrix4_SetPerspectiveTanPositiveDepth"}, {"address": "00050ec8", "name": "Matrix4_Zero"}, {"address": "000c98c8", "name": "Raster_Ctor"}, {"address": "000b4f64", "name": "Raster_SetCurrentTexture"}, {"address": "000b505c", "name": "RenderQueue_Clear"}, {"address": "000b4e7c", "name": "RenderQueue_Ctor"}, {"address": "000b4e50", "name": "RenderQueue_SetEnabled"}, {"address": "000b4e24", "name": "RenderQueue_SetReverse"}, {"address": "000b50f0", "name": "RenderState_ResetClip"}, {"address": "000cf310", "name": "Renderer_BuildClipPlanes"}, {"address": "000b4d0c", "name": "Renderer_SetViewMatrixDuplicate"}, {"address": "0000f258", "name": "S3dBase_Ctor"}, {"address": "0000f1b4", "name": "S3dLog_Ctor"}, {"address": "000afb0c", "name": "ScreenDescriptor_GetAspectRatio"}, {"address": "00031e98", "name": "ScreenDescriptor_GetHeight"}, {"address": "00031ec0", "name": "ScreenDescriptor_GetWidth"}, {"address": "000d7bb0", "name": "Texture_Ctor"}, {"address": "000d7ff8", "name": "Texture_Resize"}, {"address": "000d75e0", "name": "Viewport_SetBounds"}, {"address": "0013a2d4", "name": "operator_new"}]
// refs: ["0x00000000<0x00153608", "0x00008000", "0x0000f1b4", "0x0000f258", "0x00010000", "0x00010d60", "0x00010d98", "0x00011348", "0x00011750", "0x00013860", "0x00022184", "0x00031af8", "0x00031e98", "0x00031ec0", "0x00050ec8", "0x000afb0c", "0x000b053c", "0x000b056c", "0x000b058c", "0x000b05bc", "0x000b08f4", "0x000b096c", "0x000b0a14", "0x000b0acc", "0x000b0cac<0x0015b608", "0x000b4d0c", "0x000b4e24", "0x000b4e50", "0x000b4e7c", "0x000b4f64", "0x000b4fb8", "0x000b505c", "0x000b508c", "0x000b50f0", "0x000c98c8", "0x000cf310", "0x000d75e0", "0x000d7bb0", "0x000d7ff8", "0x0011ac98", "0x0011b110", "0x001223ac", "0x0013a2d4", "0x00153608", "0x0015b608<0x000b0acc"]


// Construct renderer matrices/viewport/light/stream state and owned Raster/current Texture. Initial
// model and view are identity; projection is PerspectiveTanMatrix(angle 0x400, descriptor aspect
// +0x08, near 0x10000, far 0x8c0000), then viewProjection is recomputed. Initial cull mode is 2,
// lighting and ambient-only are 0, material directional scale is 0x8000, object/animated/minimum
// intensities are 0, and light parameters reset to local zero with global direction (0,0,1) and
// scale 1. Allocate/resize the frame Texture and bind it to Raster.

Renderer * Renderer_ctor(Renderer *this,void *screenDescriptor)

{
  Renderer *pRVar1;
  Renderer *pRVar2;
  int iVar3;
  Raster *this_00;
  s3dBase *psVar4;
  void *pvVar5;
  int local_80;
  void *local_7c;
  int local_78;
  undefined1 *local_74;
  Matrix4 MStack_70;
  Fixed local_2c;
  Fixed local_28;
  int local_24;
  undefined4 *local_20;
  Renderer *local_1c;
  
  local_20 = screenDescriptor;
  local_1c = this;
  S3dBase_Ctor(&this->base);
  (local_1c->base).vtable = PTR_vtable_Renderer_functions_000b0acc;
  Fixed_Zero((undefined4 *)local_1c->aState);
  Matrix4_Zero((undefined4 *)(local_1c->aState + 4));
  Matrix4_Zero((undefined4 *)(local_1c->aState + 0x44));
  Matrix4_Zero((undefined4 *)(local_1c->aState + 0x84));
  Matrix4_Zero((undefined4 *)(local_1c->aState + 0xc4));
  Matrix4_Zero((undefined4 *)(local_1c->aState + 0x104));
  Matrix4_Zero((undefined4 *)(local_1c->aState + 0x144));
  RenderState_ResetClip((int)(local_1c->aState + 0x184));
  ClipPlaneArray_Ctor((undefined4 *)(local_1c->aState + 0x1ac));
  S3dLog_Ctor((s3dLog *)(local_1c->aState + 0x2b4));
  FixedVec3_Zero((undefined4 *)(local_1c->aState + 0x2c8));
  *(undefined4 *)(local_1c->aState + 0x2d4) = 0;
  *(undefined4 *)(local_1c->aState + 0x2ec) = 0;
  *(undefined4 *)(local_1c->aState + 0x2f0) = 0;
  local_74 = local_1c->aState + 0x2f4;
  for (local_78 = 1; local_78 != -1; local_78 = local_78 + -1) {
    RenderQueue_Clear((int)local_74);
    local_74 = local_74 + 8;
  }
  local_7c = local_1c->aState + 0x304;
  for (local_80 = 0x7ff; local_80 != -1; local_80 = local_80 + -1) {
    ClipVertex_Ctor(local_7c);
    local_7c = (void *)((int)local_7c + 0x34);
  }
  local_1c->aState[0x1a310] = 1;
  Fixed_Set((undefined4 *)(local_1c->aState + 0x1a314),0);
  Fixed_Set((undefined4 *)(local_1c->aState + 0x1a318),0);
  *(undefined4 *)(local_1c->aState + 0x1a31c) = 0;
  *(undefined4 *)(local_1c->aState + 0x1a320) = 2;
  local_1c->aState[0x1a324] = 0;
  local_1c->aState[0x1a325] = 0;
  LightParameters_Reset(local_1c->aState + 0x1a328);
  Fixed_Set((undefined4 *)(local_1c->aState + 0x1a348),0x8000);
  Fixed_Zero((undefined4 *)(local_1c->aState + 0x1a34c));
  Fixed_Set((undefined4 *)(local_1c->aState + 0x1a350),0);
  Fixed_Set((undefined4 *)(local_1c->aState + 0x1a354),0);
  Fixed_Zero((undefined4 *)(local_1c->aState + 0x1a358));
  Fixed_Set((undefined4 *)(local_1c->aState + 0x1a35c),0);
  pRVar1 = local_1c;
  local_1c->aState[0x1a360] = 0;
  local_1c->pRaster = 0;
  local_1c->pFunctionSelector = (void *)0x0;
  local_1c->pFrameTexture = (void *)0x0;
  local_1c->pTexture = (void *)0x0;
  iVar3 = ScreenDescriptor_GetWidth(local_20);
  pRVar2 = local_1c;
  pRVar1->nWidth = iVar3;
  iVar3 = ScreenDescriptor_GetHeight((int)local_20);
  pRVar2->nHeight = iVar3;
  local_24 = ScreenDescriptor_GetAspectRatio(local_20);
  Fixed_Copy((undefined4 *)local_1c->aState,&local_24);
  FixedVec3_ZeroDuplicate((undefined4 *)(local_1c->aState + 0x2c8));
  Matrix4_Identity((undefined4 *)(local_1c->aState + 4));
  Matrix4_Identity((undefined4 *)(local_1c->aState + 0x84));
  Fixed_Set(&local_28,0x10000);
  Fixed_Set(&local_2c,0x8c0000);
  Matrix4_SetPerspectiveTanPositiveDepth
            ((Matrix4 *)(local_1c->aState + 0xc4),0x400,*(Fixed *)local_1c->aState,local_28,local_2c
            );
  Matrix4_Multiply(&MStack_70,(Matrix4 *)(local_1c->aState + 0x84),
                   (Matrix4 *)(local_1c->aState + 0xc4));
  Matrix4_Copy((Matrix4 *)(local_1c->aState + 0x104),&MStack_70);
  Viewport_SetBounds((RendererViewport *)(local_1c->aState + 0x184),0,0,local_1c->nWidth,
                     local_1c->nHeight);
  Renderer_BuildClipPlanes((int *)(local_1c->aState + 0x1ac),(int *)(local_1c->aState + 0x104));
  pRVar1 = local_1c;
  this_00 = operator_new(0x1e6c);
  if (this_00 != (Raster *)0x0) {
    Raster_Ctor(this_00,local_20);
  }
  pRVar2 = local_1c;
  pRVar1->pRaster = this_00;
  psVar4 = operator_new(0x58);
  if (psVar4 != (s3dBase *)0x0) {
    Texture_Ctor(psVar4);
  }
  pRVar2->pFrameTexture = psVar4;
  Texture_Resize(local_1c->pFrameTexture,local_1c->nWidth,local_1c->nHeight,2);
  Raster_SetCurrentTexture(local_1c->pRaster,local_1c->pFrameTexture);
  pRVar1 = local_1c;
  pvVar5 = operator_new(0x378);
  if (pvVar5 != (void *)0x0) {
    RenderQueue_Ctor((int)pvVar5);
  }
  pRVar1->pFunctionSelector = pvVar5;
  RenderQueue_SetEnabled(local_1c->pFunctionSelector,local_1c);
  RenderQueue_SetReverse((int)local_1c->pFunctionSelector,local_1c->pRaster);
  Renderer_SetViewMatrixDuplicate
            ((int)local_1c->pFunctionSelector,(undefined4 *)(local_1c->aState + 0x184));
  return local_1c;
}


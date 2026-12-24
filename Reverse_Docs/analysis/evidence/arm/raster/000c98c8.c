// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000c98c8
// Existing name: Raster_Ctor
// Exact native signature: Raster * __stdcall Raster_Ctor(Raster * this, void * screenDescriptor)
// Body: 0x000c98c8..0x000c9c2b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000b0454", "name": "Renderer_ctor"}]
// callees: [{"address": "000aebc0", "name": "BasicShader_CtorDuplicate"}, {"address": "000b4fb8", "name": "ClipVertex_Ctor"}, {"address": "00031020", "name": "Color565_Ctor"}, {"address": "00011348", "name": "Fixed_Zero"}, {"address": "000aeff4", "name": "FogShader_Ctor"}, {"address": "000c8310", "name": "Raster_InitializeEdgeFunctions"}, {"address": "00031dc4", "name": "Raster_SelectShader"}, {"address": "0000f258", "name": "S3dBase_Ctor"}, {"address": "0000f21c", "name": "S3dIO_Ctor"}, {"address": "0000f1b4", "name": "S3dLog_Ctor"}, {"address": "00031e98", "name": "ScreenDescriptor_GetHeight"}, {"address": "00031ec0", "name": "ScreenDescriptor_GetWidth"}, {"address": "0013a2d4", "name": "operator_new"}]
// refs: ["0x0000f1b4", "0x0000f21c", "0x0000f258", "0x00010000<0x00153978", "0x00011348", "0x00031020", "0x00031dc4", "0x00031e98", "0x00031ec0", "0x000aebc0", "0x000aeff4", "0x000b4fb8", "0x000c8310", "0x000c9908", "0x000c9938", "0x000c9b20", "0x000c9b9c", "0x000c9c2c", "0x000c9dd0<0x0015b978", "0x0013a2d4", "0x00153978", "0x0015b978<0x000c9c2c"]


Raster * Raster_Ctor(Raster *this,void *screenDescriptor)

{
  int iVar1;
  BasicShader *pBVar2;
  FogShader *pFVar3;
  int local_28;
  void *local_24;
  
  S3dBase_Ctor((s3dBase *)this);
  *(undefined **)this->aBase = PTR_vtable_Raster_functions_000c9c2c;
  local_24 = this->aBase + 0x54;
  for (local_28 = 7; local_28 != -1; local_28 = local_28 + -1) {
    ClipVertex_Ctor(local_24);
    local_24 = (void *)((int)local_24 + 0x34);
  }
  S3dIO_Ctor((s3dIO *)this->aUnknownState);
  S3dLog_Ctor((s3dLog *)(this->aUnknownState + 0xc));
  this->pBackBuffer = (uint *)0x0;
  this->pPreviousTexture = (void *)0x0;
  this->pCurrentTexture = (void *)0x0;
  this->pTexture = (void *)0x0;
  this->pDetailTexture = (void *)0x0;
  Fixed_Zero((undefined4 *)(this->aRemainingState + 800));
  Fixed_Zero((undefined4 *)(this->aRemainingState + 0x324));
  Color565_Ctor(this->aRemainingState + 0x3bc);
  this->aRemainingState[0x3be] = 1;
  this->aRemainingState[0x3bf] = 1;
  this->aRemainingState[0x3c0] = 0;
                    // Initialize Raster texture-enable byte +0x1e4d to zero. Raster_SetTexture at
                    // 0xca194 stores/caches the texture but does not enable texturing;
                    // Renderer_PrepareDrawState derives the enable from UV availability and a
                    // nonnull texture.
  this->aRemainingState[0x3c1] = 0;
  this->aRemainingState[0x3c2] = 0;
  this->aRemainingState[0x3c3] = 0;
  this->aRemainingState[0x3c4] = 0;
  *(undefined4 *)(this->aRemainingState + 0x3c8) = 0;
  *(undefined4 *)(this->aRemainingState + 0x3cc) = 0;
  iVar1 = ScreenDescriptor_GetWidth(screenDescriptor);
  this->nWidth = iVar1;
  iVar1 = ScreenDescriptor_GetHeight((int)screenDescriptor);
  this->nHeight = iVar1;
  Raster_InitializeEdgeFunctions(this);
  pBVar2 = operator_new(0x14);
  if (pBVar2 != (BasicShader *)0x0) {
    BasicShader_CtorDuplicate(&pBVar2->pVtable,screenDescriptor);
  }
  this->pBasicShader = pBVar2;
  pFVar3 = operator_new(0x38);
  if (pFVar3 != (FogShader *)0x0) {
    FogShader_Ctor((undefined4 *)pFVar3,screenDescriptor);
  }
  this->pFogShader = pFVar3;
  this->nShaderEnabled = 0;
  Raster_SelectShader(this,(BasicShader *)0x0);
  return this;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000b20d4
// Existing name: Renderer_TransformVertex
// Exact native signature: void __stdcall Renderer_TransformVertex(Renderer * this, int * source, RendererClipVertex * output)
// Body: 0x000b20d4..0x000b23df
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000b1404", "name": "Renderer_DrawIndexed"}, {"address": "000b106c", "name": "Renderer_DrawSequential"}]
// callees: [{"address": "000b577c", "name": "Texture_GetFixedHeight"}, {"address": "000b57ac", "name": "Texture_GetFixedWidth"}]
// refs: ["0x00008000", "0x00010000", "0x000b2130", "0x000b21d8", "0x000b21f0", "0x000b2278", "0x000b229c", "0x000b22a4", "0x000b22ac", "0x000b22b4", "0x000b22bc", "0x000b22cc", "0x000b23ac", "0x000b23cc", "0x000b23d4", "0x000b577c", "0x000b57ac"]


// Transform one ordinary/indexed SOJ vertex. Palette X/Y use rows 0/1 and camera Z uses the full
// row 3 (m3,m7,m11,m15); non-palette Z uses row 2. Dot products use signed 64-bit accumulation with
// one shift. Palette indices are direct with no >>16 or bounds check. Side flags use x/y versus z;
// near is z<0x10000 and this non-stream far test is z>0xa00000.

void Renderer_TransformVertex(Renderer *this,int *source,RendererClipVertex *output)

{
  longlong lVar1;
  longlong lVar2;
  int *piVar3;
  RendererClipVertex *extraout_r1;
  Renderer *pRVar4;
  int *piVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  
  pRVar4 = *(Renderer **)(this->aState + 0x2d4);
  if (*(int *)(this->aState + 0x2d8) == 0) {
    uVar6 = 0;
  }
  else {
    uVar6 = 0xffffffff;
  }
  if (((uint)pRVar4 & 0x10 & uVar6) == 0) {
    if (((uint)pRVar4 & 0x10) != 0) {
      source = source + 1;
    }
    iVar7 = *source;
    iVar8 = source[1];
    iVar9 = source[2];
    piVar3 = source + 3;
    lVar1 = (longlong)*(int *)(this->aState + 0x164) * (longlong)iVar9 +
            (longlong)*(int *)(this->aState + 0x154) * (longlong)iVar8 +
            (longlong)iVar7 * (longlong)*(int *)(this->aState + 0x144);
    output->nCameraX =
         ((uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10) +
         *(int *)(this->aState + 0x174);
    lVar1 = (longlong)*(int *)(this->aState + 0x168) * (longlong)iVar9 +
            (longlong)*(int *)(this->aState + 0x158) * (longlong)iVar8 +
            (longlong)iVar7 * (longlong)*(int *)(this->aState + 0x148);
    output->nCameraY =
         ((uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10) +
         *(int *)(this->aState + 0x178);
    lVar1 = (longlong)*(int *)(this->aState + 0x170) * (longlong)iVar9 +
            (longlong)*(int *)(this->aState + 0x160) * (longlong)iVar8 +
            (longlong)iVar7 * (longlong)*(int *)(this->aState + 0x150);
    output->nCameraZ =
         ((uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10) +
         *(int *)(this->aState + 0x180);
  }
  else {
    iVar7 = source[1];
    iVar8 = source[2];
    piVar5 = (int *)(*(int *)(this->aState + 0x2d8) + *source * 0x40);
    piVar3 = source + 4;
    iVar9 = source[3];
    lVar1 = (longlong)piVar5[8] * (longlong)iVar9 +
            (longlong)piVar5[4] * (longlong)iVar8 + (longlong)iVar7 * (longlong)*piVar5;
    output->nCameraX = ((uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10) + piVar5[0xc]
    ;
    lVar1 = (longlong)piVar5[9] * (longlong)iVar9 +
            (longlong)piVar5[5] * (longlong)iVar8 + (longlong)iVar7 * (longlong)piVar5[1];
    output->nCameraY = ((uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10) + piVar5[0xd]
    ;
    lVar1 = (longlong)piVar5[0xb] * (longlong)iVar9 +
            (longlong)piVar5[7] * (longlong)iVar8 + (longlong)iVar7 * (longlong)piVar5[3];
    output->nCameraZ = ((uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10) + piVar5[0xf]
    ;
  }
  iVar7 = 0;
  iVar8 = output->nCameraX;
  iVar9 = output->nCameraY;
  iVar10 = output->nCameraZ;
  uVar6 = (uint)(iVar8 + iVar10 < 0 != SCARRY4(iVar8,iVar10));
  if (iVar10 < iVar8) {
    uVar6 = uVar6 | 2;
  }
  if (iVar9 + iVar10 < 0 != SCARRY4(iVar9,iVar10)) {
    uVar6 = uVar6 | 8;
  }
  if (iVar10 < iVar9) {
    uVar6 = uVar6 | 4;
  }
  if (iVar10 < 0x10000) {
    uVar6 = uVar6 | 0x10;
  }
  if (0xa00000 < iVar10) {
    uVar6 = uVar6 | 0x20;
  }
  output->wCacheFlags = 0;
  output->wClipFlags = (ushort)uVar6;
  if (((uint)pRVar4 & 2) != 0) {
    iVar7 = *piVar3;
    uVar6 = piVar3[1];
    iVar8 = piVar3[2];
    piVar3 = piVar3 + 3;
    output->nNormalX = iVar7;
    output->nNormalY = uVar6;
    output->nNormalZ = iVar8;
  }
  if (((uint)pRVar4 & 4) != 0) {
    if (*(int *)(this->aState + 0x1a31c) == 3) {
      lVar1 = (longlong)*(int *)(this->aState + 0x28) * (longlong)iVar8 +
              (longlong)*(int *)(this->aState + 0x18) * (longlong)(int)uVar6 +
              (longlong)iVar7 * (longlong)*(int *)(this->aState + 8);
      iVar7 = Texture_GetFixedWidth(this->pTexture);
      iVar8 = 0xb2370;
      piVar3 = (int *)Texture_GetFixedHeight(this->pTexture);
      lVar2 = (longlong)((iVar8 >> 1) + 0x8000) * (longlong)iVar7;
      lVar1 = (longlong)
              (((int)((uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10) >> 1) + 0x8000)
              * (longlong)(int)piVar3;
      extraout_r1->nU = (uint)lVar2 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10;
      extraout_r1->nV = (uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10;
      output = extraout_r1;
      pRVar4 = this;
    }
    else {
      iVar7 = *(int *)(this->aState + 0x1a318);
      piVar5 = piVar3 + 1;
      iVar8 = *piVar3;
      piVar3 = piVar3 + 2;
      iVar9 = *piVar5;
      output->nU = *(int *)(this->aState + 0x1a314) + iVar8;
      output->nV = iVar7 + iVar9;
    }
  }
  if (((uint)pRVar4 & 8) != 0) {
    output->nIntensity = *piVar3;
  }
  return;
}


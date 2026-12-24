// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000b23e0
// Existing name: Renderer_TransformVertexStreams
// Exact native signature: void __stdcall Renderer_TransformVertexStreams(Renderer * this, RendererClipVertex * output)
// Body: 0x000b23e0..0x000b2d53
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000b1c38", "name": "Renderer_DrawIndexedTextured"}]
// callees: [{"address": "000111e4", "name": "FixedAdd"}, {"address": "0001151c", "name": "FixedGreater"}, {"address": "0001de6c", "name": "FixedLess"}, {"address": "0003e098", "name": "FixedMatrix_GetElementPointer"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "000116c8", "name": "FixedNegate"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "00011348", "name": "Fixed_Zero"}, {"address": "000b577c", "name": "Texture_GetFixedHeight"}, {"address": "000b57ac", "name": "Texture_GetFixedWidth"}]
// refs: ["0x00008000", "0x00010000", "0x00010d60", "0x00010d98", "0x00011158", "0x000111e4", "0x00011348", "0x0001151c", "0x000116c8", "0x0001de6c", "0x0003e098", "0x000b24a0", "0x000b26a8", "0x000b2894", "0x000b28fc", "0x000b2b0c", "0x000b2b78", "0x000b2ba8", "0x000b2c04", "0x000b2c44", "0x000b2c88", "0x000b2cc8", "0x000b2d0c", "0x000b2d4c", "0x000b577c", "0x000b57ac"]


// Transform one vertex from the indexed two-stream path. With a nonnull palette, an index >=
// palette count writes clip flag 0x40 and returns; clipping rejects any such vertex. Valid palette
// indices and matrices match the ordinary path, but this stream far test is z>0x8c0000. Merge
// primary/secondary position, normal, UV and color fields; texture-coordinate mode 3 uses
// model-space normal and fixed texture dimensions.

void Renderer_TransformVertexStreams(Renderer *this,RendererClipVertex *output)

{
  bool bVar1;
  int iStack_11c;
  int iStack_118;
  int local_114;
  int local_110;
  int local_10c;
  int local_108;
  undefined4 local_104;
  undefined4 local_100;
  int local_fc;
  int local_f8;
  int local_f4;
  int local_f0;
  int local_ec;
  int local_e8;
  int local_e4;
  int local_e0;
  undefined4 local_dc;
  int local_d8;
  int local_d4;
  int local_d0;
  int local_cc;
  undefined4 local_c8;
  int local_c4;
  int local_c0;
  int local_bc;
  int local_b8;
  int local_b4;
  int local_b0;
  undefined4 local_ac;
  int local_a8;
  int local_a4;
  int local_a0;
  int local_9c;
  int local_98;
  undefined4 local_94;
  int local_90;
  int local_8c;
  int local_88;
  int local_84;
  int local_80;
  undefined4 local_7c;
  int local_78;
  int local_74;
  int local_70;
  int local_6c;
  int local_68;
  undefined4 local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  undefined4 local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  undefined4 local_34;
  int *local_30;
  int local_2c;
  int local_28;
  int local_24;
  RendererClipVertex *local_20;
  Renderer *local_1c;
  
  local_24 = **(int **)(this->aState + 0x2dc);
  local_28 = *(int *)(*(int *)(this->aState + 0x2dc) + 4);
  local_2c = *(int *)(*(int *)(this->aState + 0x2dc) + 8);
  local_20 = output;
  local_1c = this;
  if (((*(uint *)(this->aState + 0x2d4) >> 4 & 1) == 0) || (*(int *)(this->aState + 0x2d8) == 0)) {
    local_88 = FixedMultiply((int *)(this->aState + 0x144),&local_24);
    local_8c = FixedMultiply((int *)(local_1c->aState + 0x154),&local_28);
    local_84 = FixedAdd(&local_88,&local_8c);
    local_90 = FixedMultiply((int *)(local_1c->aState + 0x164),&local_2c);
    local_80 = FixedAdd(&local_84,&local_90);
    local_7c = FixedAdd(&local_80,(int *)(local_1c->aState + 0x174));
    Fixed_Copy(&local_20->nCameraX,&local_7c);
    local_a0 = FixedMultiply((int *)(local_1c->aState + 0x148),&local_24);
    local_a4 = FixedMultiply((int *)(local_1c->aState + 0x158),&local_28);
    local_9c = FixedAdd(&local_a0,&local_a4);
    local_a8 = FixedMultiply((int *)(local_1c->aState + 0x168),&local_2c);
    local_98 = FixedAdd(&local_9c,&local_a8);
    local_94 = FixedAdd(&local_98,(int *)(local_1c->aState + 0x178));
    Fixed_Copy(&local_20->nCameraY,&local_94);
    local_b8 = FixedMultiply((int *)(local_1c->aState + 0x150),&local_24);
    local_bc = FixedMultiply((int *)(local_1c->aState + 0x160),&local_28);
    local_b4 = FixedAdd(&local_b8,&local_bc);
    local_c0 = FixedMultiply((int *)(local_1c->aState + 0x170),&local_2c);
    local_b0 = FixedAdd(&local_b4,&local_c0);
    local_ac = FixedAdd(&local_b0,(int *)(local_1c->aState + 0x180));
    Fixed_Copy(&local_20->nCameraZ,&local_ac);
  }
  else {
    if (this->dwMatrixPaletteCount <= *(uint *)(this->aState + 0x2e8)) {
      output->wCacheFlags = 0;
      output->wClipFlags = 0x40;
      return;
    }
    local_30 = (int *)(*(int *)(this->aState + 0x2d8) + *(int *)(this->aState + 0x2e8) * 0x40);
    local_40 = FixedMultiply(local_30,&local_24);
    local_44 = FixedMultiply(local_30 + 4,&local_28);
    local_3c = FixedAdd(&local_40,&local_44);
    local_48 = FixedMultiply(local_30 + 8,&local_2c);
    local_38 = FixedAdd(&local_3c,&local_48);
    local_34 = FixedAdd(&local_38,local_30 + 0xc);
    Fixed_Copy(&local_20->nCameraX,&local_34);
    local_58 = FixedMultiply(local_30 + 1,&local_24);
    local_5c = FixedMultiply(local_30 + 5,&local_28);
    local_54 = FixedAdd(&local_58,&local_5c);
    local_60 = FixedMultiply(local_30 + 9,&local_2c);
    local_50 = FixedAdd(&local_54,&local_60);
    local_4c = FixedAdd(&local_50,local_30 + 0xd);
    Fixed_Copy(&local_20->nCameraY,&local_4c);
    local_70 = FixedMultiply(local_30 + 3,&local_24);
    local_74 = FixedMultiply(local_30 + 7,&local_28);
    local_6c = FixedAdd(&local_70,&local_74);
    local_78 = FixedMultiply(local_30 + 0xb,&local_2c);
    local_68 = FixedAdd(&local_6c,&local_78);
    local_64 = FixedAdd(&local_68,local_30 + 0xf);
    Fixed_Copy(&local_20->nCameraZ,&local_64);
  }
  if ((*(uint *)(local_1c->aState + 0x2d4) >> 1 & 1) != 0) {
    Fixed_Copy(&local_20->nNormalX,*(undefined4 **)(local_1c->aState + 0x2e0));
    Fixed_Copy(&local_20->nNormalY,(undefined4 *)(*(int *)(local_1c->aState + 0x2e0) + 4));
    Fixed_Copy(&local_20->nNormalZ,(undefined4 *)(*(int *)(local_1c->aState + 0x2e0) + 8));
  }
  if (local_1c->aState[0x1a363] != '\0') {
    if (*(int *)(local_1c->aState + 0x1a31c) == 3) {
      Fixed_Zero(&local_30);
      Fixed_Zero(&local_c4);
      local_d0 = FixedMultiply((int *)(local_1c->aState + 4),&local_20->nNormalX);
      local_d4 = FixedMultiply((int *)(local_1c->aState + 0x14),&local_20->nNormalY);
      local_cc = FixedAdd(&local_d0,&local_d4);
      local_d8 = FixedMultiply((int *)(local_1c->aState + 0x24),&local_20->nNormalZ);
      local_c8 = FixedAdd(&local_cc,&local_d8);
      Fixed_Copy(&local_30,&local_c8);
      local_e4 = FixedMultiply((int *)(local_1c->aState + 8),&local_20->nNormalX);
      local_e8 = FixedMultiply((int *)(local_1c->aState + 0x18),&local_20->nNormalY);
      local_e0 = FixedAdd(&local_e4,&local_e8);
      local_ec = FixedMultiply((int *)(local_1c->aState + 0x28),&local_20->nNormalZ);
      local_dc = FixedAdd(&local_e0,&local_ec);
      Fixed_Copy(&local_c4,&local_dc);
      local_30 = (int *)(((int)local_30 >> 1) + 0x8000);
      local_c4 = (local_c4 >> 1) + 0x8000;
      local_f4 = Texture_GetFixedWidth(local_1c->pTexture);
      local_f0 = FixedMultiply((int *)&local_30,&local_f4);
      Fixed_Copy(&local_20->nU,&local_f0);
      local_fc = Texture_GetFixedHeight(local_1c->pTexture);
      local_f8 = FixedMultiply(&local_c4,&local_fc);
      Fixed_Copy(&local_20->nV,&local_f8);
    }
    else {
      local_100 = FixedAdd(*(int **)(local_1c->aState + 0x2e4),(int *)(local_1c->aState + 0x1a314));
      Fixed_Copy(&local_20->nU,&local_100);
      local_104 = FixedAdd((int *)(*(int *)(local_1c->aState + 0x2e4) + 4),
                           (int *)(local_1c->aState + 0x1a318));
      Fixed_Copy(&local_20->nV,&local_104);
    }
  }
  if ((*(uint *)(local_1c->aState + 0x2d4) >> 3 & 1) != 0) {
    Fixed_Copy(&local_20->nIntensity,*(undefined4 **)(local_1c->aState + 0x2e0));
  }
  local_20->wCacheFlags = 0;
  local_20->wClipFlags = 0;
  local_108 = FixedNegate(&local_20->nCameraZ);
  bVar1 = FixedLess(&local_20->nCameraX,&local_108);
  if (bVar1) {
    local_20->wClipFlags = local_20->wClipFlags | 1;
  }
  else {
    local_10c = FixedMatrix_GetElementPointer(&local_20->nCameraZ);
    bVar1 = FixedGreater(&local_20->nCameraX,&local_10c);
    if (bVar1) {
      local_20->wClipFlags = local_20->wClipFlags | 2;
    }
  }
  local_110 = FixedNegate(&local_20->nCameraZ);
  bVar1 = FixedLess(&local_20->nCameraY,&local_110);
  if (bVar1) {
    local_20->wClipFlags = local_20->wClipFlags | 8;
  }
  else {
    local_114 = FixedMatrix_GetElementPointer(&local_20->nCameraZ);
    bVar1 = FixedGreater(&local_20->nCameraY,&local_114);
    if (bVar1) {
      local_20->wClipFlags = local_20->wClipFlags | 4;
    }
  }
  Fixed_Set(&iStack_118,0x10000);
  bVar1 = FixedLess(&local_20->nCameraZ,&iStack_118);
  if (bVar1) {
    local_20->wClipFlags = local_20->wClipFlags | 0x10;
  }
  else {
    Fixed_Set(&iStack_11c,0x8c0000);
    bVar1 = FixedGreater(&local_20->nCameraZ,&iStack_11c);
    if (bVar1) {
      local_20->wClipFlags = local_20->wClipFlags | 0x20;
    }
  }
  return;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x001127c8
// Existing name: BillboardGroup_Render
// Exact native signature: void __stdcall BillboardGroup_Render(BillboardGroup * this)
// Body: 0x001127c8..0x00112c7b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000111e4", "name": "FixedAdd"}, {"address": "0001151c", "name": "FixedGreater"}, {"address": "0003e098", "name": "FixedMatrix_GetElementPointer"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "000116c8", "name": "FixedNegate"}, {"address": "00011608", "name": "FixedSubtract"}, {"address": "000112c4", "name": "FixedVec3_CopyCtor"}, {"address": "00011054", "name": "FixedVec3_Subtract"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "000b106c", "name": "Renderer_DrawSequential"}, {"address": "0003e1e4", "name": "Renderer_SetBlendMode"}, {"address": "0003e1b0", "name": "Renderer_SetCullMode"}, {"address": "00031b98", "name": "Renderer_SetLightingEnabled"}, {"address": "000ec6b8", "name": "Renderer_SetMatrixPalette"}, {"address": "0003e16c", "name": "Renderer_SetModelMatrix"}, {"address": "0003e344", "name": "Renderer_SetTexture"}, {"address": "0003e2a4", "name": "Renderer_SetTextureCoordinateMode"}, {"address": "0003e250", "name": "Renderer_SetTextureOffset"}, {"address": "0003e140", "name": "Renderer_SetVertexBuffer"}, {"address": "0003e0c0", "name": "VertexBuffer_GetVertex"}]
// refs: ["0x00010d60", "0x00010d98", "0x00011054", "0x00011158", "0x000111e4", "0x000112c4", "0x0001151c", "0x00011608", "0x000116c8", "0x00031b98", "0x0003e098", "0x0003e0c0", "0x0003e140", "0x0003e16c", "0x0003e1b0", "0x0003e1e4", "0x0003e250", "0x0003e2a4", "0x0003e344", "0x000b106c", "0x000ec6b8", "0x001128f0", "0x001129c8", "0x00112c44"]


// For each non-back-facing billboard, write a camera-roll-aligned strip at its position and draw
// two textured triangles. Skip records whose XZ facing dot product is negative.

void BillboardGroup_Render(BillboardGroup *this)

{
  undefined4 *puVar1;
  bool bVar2;
  Camera *pCVar3;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  int local_ac;
  int local_a8;
  int local_a4;
  int local_a0;
  int local_9c;
  int iStack_98;
  int local_94;
  undefined4 *local_90;
  int *local_8c;
  Matrix4 local_88;
  Vec3 VStack_48;
  Vec3 VStack_38;
  undefined4 local_24;
  undefined4 local_20;
  BillboardGroup *local_1c;
  
  local_1c = this;
  Renderer_SetLightingEnabled((int)this->pRenderer,0);
  Renderer_SetTexture((int)local_1c->pRenderer,(void *)local_1c->dwBlendMode);
  Renderer_SetTextureCoordinateMode((int)local_1c->pRenderer,0);
  Fixed_Set(&local_20,0);
  Fixed_Set(&local_24,0);
  Renderer_SetTextureOffset((int)local_1c->pRenderer,local_20,local_24);
  Renderer_SetBlendMode(local_1c->pRenderer,(local_1c->vertices).dwFormat);
  Renderer_SetCullMode(local_1c->pRenderer,0);
  Renderer_SetMatrixPalette((int)local_1c->pRenderer,0,0);
  FixedVec3_CopyCtor(&VStack_38,&local_1c->pCamera->position);
  FixedVec3_Subtract(&VStack_48,&local_1c->pCamera->target,&VStack_38);
  pCVar3 = local_1c->pCamera;
  local_88.aValues[0] = *(int *)(pCVar3->aState11c + 8);
  local_88.aValues[1] = *(int *)(pCVar3->aState11c + 0xc);
  local_88.aValues[2] = *(int *)(pCVar3->aState11c + 0x10);
  local_88.aValues[3] = *(int *)(pCVar3->aState11c + 0x14);
  local_88.aValues[4] = *(int *)(pCVar3->aState11c + 0x18);
  local_88.aValues[5] = *(int *)(pCVar3->aState11c + 0x1c);
  local_88.aValues[6] = *(int *)(pCVar3->aState11c + 0x20);
  local_88.aValues[7] = *(int *)(pCVar3->aState11c + 0x24);
  local_88.aValues[8] = *(int *)(pCVar3->aState11c + 0x28);
  local_88.aValues[9] = *(int *)(pCVar3->aState11c + 0x2c);
  local_88.aValues[10] = *(int *)(pCVar3->aState11c + 0x30);
  local_88.aValues[0xb] = *(int *)(pCVar3->aState11c + 0x34);
  local_88.aValues[0xc] = *(int *)(pCVar3->aState11c + 0x38);
  local_88.aValues[0xd] = *(int *)(pCVar3->aState11c + 0x3c);
  local_88.aValues[0xe] = *(int *)(pCVar3->aState11c + 0x40);
  local_88.aValues[0xf] = *(int *)(pCVar3->aState11c + 0x44);
  for (local_94 = 0; local_94 < *(short *)((int)&local_1c->ppBillboards + 2);
      local_94 = local_94 + 1) {
    local_8c = *(int **)(local_94 * 4 + (int)local_1c->pTexture);
    Fixed_Set(&iStack_98,0);
    local_a4 = FixedSubtract(local_8c + 2,&VStack_38.nX);
    local_a0 = FixedMultiply(&local_a4,&VStack_48.nX);
    local_ac = FixedSubtract(local_8c + 4,&VStack_38.nZ);
    local_a8 = FixedMultiply(&local_ac,&VStack_48.nZ);
    local_9c = FixedAdd(&local_a0,&local_a8);
    bVar2 = FixedGreater(&iStack_98,&local_9c);
    if (!bVar2) {
      Fixed_Copy(local_88.aValues + 0xc,local_8c + 2);
      Fixed_Copy(local_88.aValues + 0xd,local_8c + 3);
      Fixed_Copy(local_88.aValues + 0xe,local_8c + 4);
      Renderer_SetModelMatrix(local_1c->pRenderer,&local_88);
      local_90 = VertexBuffer_GetVertex((SojVertices *)&(local_1c->vertices).dwStrideWords,0);
      local_b0 = FixedNegate(local_8c);
      puVar1 = local_90;
      local_90 = local_90 + 1;
      Fixed_Copy(puVar1,&local_b0);
      local_b4 = FixedNegate(local_8c + 1);
      puVar1 = local_90;
      local_90 = local_90 + 1;
      Fixed_Copy(puVar1,&local_b4);
      local_90 = VertexBuffer_GetVertex((SojVertices *)&(local_1c->vertices).dwStrideWords,1);
      local_b8 = FixedNegate(local_8c);
      puVar1 = local_90;
      local_90 = local_90 + 1;
      Fixed_Copy(puVar1,&local_b8);
      local_bc = FixedMatrix_GetElementPointer(local_8c + 1);
      puVar1 = local_90;
      local_90 = local_90 + 1;
      Fixed_Copy(puVar1,&local_bc);
      local_90 = VertexBuffer_GetVertex((SojVertices *)&(local_1c->vertices).dwStrideWords,2);
      local_c0 = FixedMatrix_GetElementPointer(local_8c);
      puVar1 = local_90;
      local_90 = local_90 + 1;
      Fixed_Copy(puVar1,&local_c0);
      local_c4 = FixedNegate(local_8c + 1);
      puVar1 = local_90;
      local_90 = local_90 + 1;
      Fixed_Copy(puVar1,&local_c4);
      local_90 = VertexBuffer_GetVertex((SojVertices *)&(local_1c->vertices).dwStrideWords,3);
      local_c8 = FixedMatrix_GetElementPointer(local_8c);
      puVar1 = local_90;
      local_90 = local_90 + 1;
      Fixed_Copy(puVar1,&local_c8);
      local_cc = FixedMatrix_GetElementPointer(local_8c + 1);
      puVar1 = local_90;
      local_90 = local_90 + 1;
      Fixed_Copy(puVar1,&local_cc);
      Renderer_SetVertexBuffer
                (local_1c->pRenderer,(SojVertices *)&(local_1c->vertices).dwStrideWords);
      Renderer_DrawSequential(local_1c->pRenderer,5,0,2);
    }
  }
  Renderer_SetBlendMode(local_1c->pRenderer,0);
  Renderer_SetCullMode(local_1c->pRenderer,2);
  Renderer_SetLightingEnabled((int)local_1c->pRenderer,1);
  return;
}


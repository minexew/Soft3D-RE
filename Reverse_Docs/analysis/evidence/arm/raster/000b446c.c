// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000b446c
// Existing name: Renderer_RenderSprite
// Exact native signature: void __stdcall Renderer_RenderSprite(Renderer * renderer, Vec3 * position, ScreenRect * sourceRect, ushort color)
// Body: 0x000b446c..0x000b4a6b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000111e4", "name": "FixedAdd"}, {"address": "0001deac", "name": "FixedDivide"}, {"address": "00013ab4", "name": "FixedGreaterEqual"}, {"address": "00011654", "name": "FixedLessEqual"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "00011230", "name": "FixedShiftRight"}, {"address": "00011608", "name": "FixedSubtract"}, {"address": "000b58ec", "name": "FixedToInt"}, {"address": "00013860", "name": "FixedVec3_Zero"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "00075c20", "name": "Fixed_ShiftRightAssign"}, {"address": "00031ee8", "name": "GetTextureHeight"}, {"address": "00031f10", "name": "GetTextureWidth"}, {"address": "000cec48", "name": "Texture_PrepareScaledDraw"}]
// refs: ["0x00008000", "0x00010000", "0x00010d60", "0x00010d98", "0x00011158", "0x000111e4", "0x00011230", "0x00011608", "0x00011654", "0x00013860", "0x00013ab4", "0x0001deac", "0x00031ee8", "0x00031f10", "0x00075c20", "0x000b44c8", "0x000b4548", "0x000b4628", "0x000b4658", "0x000b58ec", "0x000cec48"]


// Uncalled sprite submission using viewProjection only; never multiply by the current model matrix.
// Compute homogeneous W from row 3 (m3,m7,m11,m15), reject W<=0x10000 or W>=0x8c0000, then compute
// reciprocal=0x1000000/W. X/Y use separate fixed multiplies/adds from rows 0/1, adjusted viewport
// centers and reciprocal>>8. Source dimensions form the destination quad; raster depth is
// (reciprocal>>8)<<16 with 32-bit wrap. Identity viewProjection gives W=1 and rejects every input
// position.

void Renderer_RenderSprite(Renderer *renderer,Vec3 *position,ScreenRect *sourceRect,ushort color)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int local_d0;
  int local_cc;
  int local_c8;
  int local_c4;
  int iStack_c0;
  int local_bc;
  int iStack_b8;
  int local_b4;
  int local_b0;
  int local_ac;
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
  int iStack_60;
  int local_5c;
  int iStack_58;
  int iStack_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  undefined4 local_3c;
  int iStack_38;
  int iStack_34;
  int aiStack_30 [2];
  ushort local_26;
  ScreenRect *local_24;
  Vec3 *local_20;
  Renderer *local_1c;
  
  local_26 = color;
  local_24 = sourceRect;
  local_20 = position;
  local_1c = renderer;
  if (sourceRect == (ScreenRect *)0x0) {
    *(undefined4 *)(renderer->pRaster + 0x1f8) = 0;
    iVar3 = renderer->pRaster;
    iVar2 = GetTextureWidth(renderer->pTexture);
    *(int *)(iVar3 + 0x200) = iVar2;
    *(undefined4 *)(local_1c->pRaster + 0x1fc) = 0;
    iVar3 = local_1c->pRaster;
    iVar2 = GetTextureHeight(local_1c->pTexture);
    *(int *)(iVar3 + 0x204) = iVar2;
  }
  else {
    iVar4 = renderer->pRaster;
    iVar2 = sourceRect->nTop;
    iVar3 = sourceRect->nRight;
    iVar5 = sourceRect->nBottom;
    *(int *)(iVar4 + 0x1f8) = sourceRect->nLeft;
    *(int *)(iVar4 + 0x1fc) = iVar2;
    *(int *)(iVar4 + 0x200) = iVar3;
    *(int *)(iVar4 + 0x204) = iVar5;
  }
  FixedVec3_Zero(&iStack_38);
  local_48 = FixedMultiply((int *)(local_1c->aState + 0x110),&local_20->nX);
  local_4c = FixedMultiply((int *)(local_1c->aState + 0x120),&local_20->nY);
  local_44 = FixedAdd(&local_48,&local_4c);
  local_50 = FixedMultiply((int *)(local_1c->aState + 0x130),&local_20->nZ);
  local_40 = FixedAdd(&local_44,&local_50);
  local_3c = FixedAdd(&local_40,(int *)(local_1c->aState + 0x140));
  Fixed_Copy(aiStack_30,&local_3c);
  Fixed_Set(&iStack_54,0x10000);
  bVar1 = FixedLessEqual(aiStack_30,&iStack_54);
  if (!bVar1) {
    Fixed_Set(&iStack_58,0x8c0000);
    bVar1 = FixedGreaterEqual(aiStack_30,&iStack_58);
    if (!bVar1) {
      Fixed_Set(&iStack_60,0x1000000);
      local_5c = FixedDivide(&iStack_60,aiStack_30);
      local_70 = FixedMultiply((int *)(local_1c->aState + 0x104),&local_20->nX);
      local_74 = FixedMultiply((int *)(local_1c->aState + 0x114),&local_20->nY);
      local_6c = FixedAdd(&local_70,&local_74);
      local_78 = FixedMultiply((int *)(local_1c->aState + 0x124),&local_20->nZ);
      local_68 = FixedAdd(&local_6c,&local_78);
      local_64 = FixedAdd(&local_68,(int *)(local_1c->aState + 0x134));
      Fixed_Copy(&iStack_38,&local_64);
      local_88 = FixedMultiply((int *)(local_1c->aState + 0x108),&local_20->nX);
      local_8c = FixedMultiply((int *)(local_1c->aState + 0x118),&local_20->nY);
      local_84 = FixedAdd(&local_88,&local_8c);
      local_90 = FixedMultiply((int *)(local_1c->aState + 0x128),&local_20->nZ);
      local_80 = FixedAdd(&local_84,&local_90);
      local_7c = FixedAdd(&local_80,(int *)(local_1c->aState + 0x138));
      Fixed_Copy(&iStack_34,&local_7c);
      local_a0 = FixedMultiply(&iStack_38,&local_5c);
      local_9c = FixedShiftRight(&local_a0,8);
      local_98 = FixedMultiply(&local_9c,(int *)(local_1c->aState + 0x19c));
      local_94 = FixedAdd((int *)(local_1c->aState + 0x1a4),&local_98);
      Fixed_Copy(&iStack_38,&local_94);
      local_b0 = FixedMultiply(&iStack_34,&local_5c);
      local_ac = FixedShiftRight(&local_b0,8);
      local_a8 = FixedMultiply(&local_ac,(int *)(local_1c->aState + 0x1a0));
      local_a4 = FixedSubtract((int *)(local_1c->aState + 0x1a8),&local_a8);
      Fixed_Copy(&iStack_34,&local_a4);
      Fixed_ShiftRightAssign(&local_5c,8);
      Fixed_Set(&iStack_b8,
                (*(int *)(local_1c->pRaster + 0x200) - *(int *)(local_1c->pRaster + 0x1f8)) *
                0x10000);
      local_b4 = FixedShiftRight(&iStack_b8,1);
      Fixed_Set(&iStack_c0,
                (*(int *)(local_1c->pRaster + 0x204) - *(int *)(local_1c->pRaster + 0x1fc)) *
                0x10000);
      local_bc = FixedShiftRight(&iStack_c0,1);
      iVar3 = local_1c->pRaster;
      local_c4 = FixedSubtract(&iStack_38,&local_b4);
      iVar2 = FixedToInt(&local_c4);
      *(int *)(iVar3 + 0x208) = iVar2;
      iVar3 = local_1c->pRaster;
      local_c8 = FixedSubtract(&iStack_34,&local_bc);
      iVar2 = FixedToInt(&local_c8);
      *(int *)(iVar3 + 0x20c) = iVar2;
      iVar3 = local_1c->pRaster;
      local_cc = FixedAdd(&iStack_38,&local_b4);
      iVar2 = FixedToInt(&local_cc);
      *(int *)(iVar3 + 0x210) = iVar2;
      iVar3 = local_1c->pRaster;
      local_d0 = FixedAdd(&iStack_34,&local_bc);
      iVar2 = FixedToInt(&local_d0);
      *(int *)(iVar3 + 0x214) = iVar2;
      *(int *)(local_1c->pRaster + 0x218) = local_5c << 0x10;
      *(uint *)(local_1c->pRaster + 0x21c) = (uint)(local_26 >> 8);
      Texture_PrepareScaledDraw(local_1c->pRaster);
    }
  }
  return;
}


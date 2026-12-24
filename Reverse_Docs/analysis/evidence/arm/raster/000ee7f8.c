// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000ee7f8
// Existing name: Lensflare_Render
// Exact native signature: void __stdcall Lensflare_Render(Lensflare * this)
// Body: 0x000ee7f8..0x000eea8f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000111e4", "name": "FixedAdd"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "00011608", "name": "FixedSubtract"}, {"address": "000b58ec", "name": "FixedToInt"}, {"address": "00013860", "name": "FixedVec3_Zero"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "00031ee8", "name": "GetTextureHeight"}, {"address": "00031f10", "name": "GetTextureWidth"}, {"address": "000eeac0", "name": "Renderer_GetDepth"}, {"address": "000b3bb4", "name": "Renderer_ProjectPoint"}, {"address": "000d49c8", "name": "ScreenBlitter_BlitUnscaled"}, {"address": "00050fd0", "name": "ScreenBlitter_SetBlendMode"}, {"address": "00031f38", "name": "ScreenBlitter_SetTexture"}]
// refs: ["0x00010d98", "0x00011158", "0x000111e4", "0x00011608", "0x00013860", "0x00031ee8", "0x00031f10", "0x00031f38", "0x00050fd0", "0x000b3bb4", "0x000b58ec", "0x000d49c8", "0x000ee848", "0x000ee8d4", "0x000ee960", "0x000ee998", "0x000eea78", "0x000eea88", "0x000eeac0"]


// Project the source, require integer screen coordinates inside the target and stored depth <=
// low32(projectedDepth+100), then blit up to five enabled elements toward the exact integer screen
// center. Native sets ScreenBlitter blend mode 1 before the loop and 0 afterward. Projection
// ignores model state; element textures are centered by integer half width/height.

void Lensflare_Render(Lensflare *this)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  LensflareElement *local_5c;
  int local_58;
  int32_t local_54;
  int local_50;
  int iStack_4c;
  int local_48;
  int iStack_44;
  int local_40;
  int local_3c;
  int local_38;
  undefined1 local_31;
  Vec3 VStack_30;
  Lensflare *local_1c;
  
  local_1c = this;
  FixedVec3_Zero(&VStack_30.nX);
  local_31 = Renderer_ProjectPoint(local_1c->pRenderer,&VStack_30,&local_1c->source);
  if ((bool)local_31) {
    local_38 = FixedToInt(&VStack_30.nX);
    local_3c = FixedToInt(&VStack_30.nY);
    if ((((-1 < local_38) && (local_38 < *(int *)local_1c->pBlitter)) && (-1 < local_3c)) &&
       ((local_3c < *(int *)((int)local_1c->pBlitter + 4) &&
        (uVar1 = Renderer_GetDepth(local_1c->pRenderer,local_38,local_3c),
        (int)(uint)uVar1 <= VStack_30.nZ + 100)))) {
      Fixed_Set(&iStack_44,(*(int *)local_1c->pBlitter >> 1) << 0x10);
      local_40 = FixedSubtract(&iStack_44,&VStack_30.nX);
      Fixed_Set(&iStack_4c,(*(int *)((int)local_1c->pBlitter + 4) >> 1) << 0x10);
      local_48 = FixedSubtract(&iStack_4c,&VStack_30.nY);
      ScreenBlitter_SetBlendMode((int)local_1c->pBlitter,1);
      for (local_58 = 0; local_58 < 5; local_58 = local_58 + 1) {
        local_5c = local_1c->aElements + local_58;
        if (local_5c->nEnabled != 0) {
          local_64 = FixedMultiply(&local_40,&local_1c->aElements[local_58].nOffset);
          local_60 = FixedAdd(&VStack_30.nX,&local_64);
          iVar2 = FixedToInt(&local_60);
          iVar3 = GetTextureWidth(local_5c->pTexture);
          local_50 = iVar2 - (iVar3 >> 1);
          local_6c = FixedMultiply(&local_48,&local_5c->nOffset);
          local_68 = FixedAdd(&VStack_30.nY,&local_6c);
          iVar2 = FixedToInt(&local_68);
          iVar3 = GetTextureHeight(local_5c->pTexture);
          local_54 = iVar2 - (iVar3 >> 1);
          ScreenBlitter_SetTexture((int)local_1c->pBlitter,(int)local_5c->pTexture);
          ScreenBlitter_BlitUnscaled(local_1c->pBlitter,local_50,local_54,(int32_t *)0x0);
        }
      }
      ScreenBlitter_SetBlendMode((int)local_1c->pBlitter,0);
    }
  }
  return;
}


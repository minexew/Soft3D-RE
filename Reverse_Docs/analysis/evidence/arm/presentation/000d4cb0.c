// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000d4cb0
// Existing name: ScreenBlitter_BlitScaled
// Exact native signature: void __stdcall ScreenBlitter_BlitScaled(void * this, int32_t * destination, int32_t * sourceRect)
// Body: 0x000d4cb0..0x000d51bb
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000f8248", "name": "Dialog_BlitVisualInRect"}, {"address": "000fac78", "name": "Dialog_RenderElement"}]
// callees: [{"address": "0001deac", "name": "FixedDivide"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "00031ee8", "name": "GetTextureHeight"}, {"address": "00071a5c", "name": "GetTexturePixels"}, {"address": "00031f10", "name": "GetTextureWidth"}, {"address": "000d53c0", "name": "ScreenBlitter_SelectMode"}]
// refs: ["0x00010d60", "0x00010d98", "0x00011158", "0x0001deac", "0x00031ee8", "0x00031f10", "0x00071a5c", "0x000d4ce0", "0x000d4d00", "0x000d4d30", "0x000d4e2c", "0x000d4ea0", "0x000d4ebc", "0x000d4f1c", "0x000d4f30", "0x000d4fa4", "0x000d4fc0", "0x000d5020", "0x000d5134", "0x000d516c", "0x000d5198", "0x000d53c0"]


// Scaled blit: 16.16 source/destination ratios; clip right, left, bottom, top in that order and
// adjust source rectangle. Select one of six modes or secondary-alpha loop.

void ScreenBlitter_BlitScaled(void *this,int32_t *destination,int32_t *sourceRect)

{
  int32_t *piVar1;
  int32_t *piVar2;
  int iVar3;
  void *pvVar4;
  int32_t iVar5;
  int32_t iVar6;
  int32_t iVar7;
  code *local_78;
  int iStack_70;
  int iStack_6c;
  int iStack_68;
  int iStack_64;
  int iStack_60;
  int iStack_5c;
  int local_58;
  int iStack_54;
  int iStack_50;
  int local_4c [5];
  int sourceLeft;
  int32_t sourceTop;
  int sourceRight;
  int sourceBottom;
  int32_t *local_24;
  int32_t *local_20;
  int32_t *local_1c;
  
  if (*(int *)((int)this + 0x10) != 0) {
    local_24 = sourceRect;
    local_20 = destination;
    local_1c = this;
    if (sourceRect == (int32_t *)0x0) {
      sourceLeft = 0;
      sourceRight = GetTextureWidth(*(void **)((int)this + 0x10));
      sourceTop = 0;
      sourceBottom = GetTextureHeight((void *)local_1c[4]);
    }
    else {
      sourceLeft = *sourceRect;
      sourceTop = sourceRect[1];
      sourceRight = sourceRect[2];
      sourceBottom = sourceRect[3];
    }
    Fixed_Set(&iStack_50,(sourceRight - sourceLeft) * 0x10000);
    Fixed_Set(&iStack_54,(local_20[2] - *local_20) * 0x10000);
    local_4c[0] = FixedDivide(&iStack_50,&iStack_54);
    Fixed_Copy(local_1c + 0x13,local_4c);
    Fixed_Set(&iStack_5c,(sourceBottom - sourceTop) * 0x10000);
    Fixed_Set(&iStack_60,(local_20[3] - local_20[1]) * 0x10000);
    local_58 = FixedDivide(&iStack_5c,&iStack_60);
    Fixed_Copy(local_1c + 0x14,&local_58);
    if (0 < local_20[2]) {
      if (*local_1c < local_20[2]) {
        Fixed_Set(&iStack_64,(local_20[2] - *local_1c) * 0x10000);
        iVar3 = FixedMultiply(local_1c + 0x13,&iStack_64);
        sourceRight = sourceRight - (iVar3 >> 0x10);
        local_20[2] = *local_1c;
      }
      if (*local_20 < *local_1c) {
        if (*local_20 < 0) {
          Fixed_Set(&iStack_68,*local_20 * -0x10000);
          iVar3 = FixedMultiply(local_1c + 0x13,&iStack_68);
          sourceLeft = sourceLeft + (iVar3 >> 0x10);
          *local_20 = 0;
        }
        if (0 < local_20[3]) {
          if (local_1c[1] < local_20[3]) {
            Fixed_Set(&iStack_6c,(local_20[3] - local_1c[1]) * 0x10000);
            iVar3 = FixedMultiply(local_1c + 0x14,&iStack_6c);
            sourceBottom = sourceBottom - (iVar3 >> 0x10);
            local_20[3] = local_1c[1];
          }
          if (local_20[1] < local_1c[1]) {
            if (local_20[1] < 0) {
              Fixed_Set(&iStack_70,local_20[1] * -0x10000);
              iVar3 = FixedMultiply(local_1c + 0x14,&iStack_70);
              sourceTop = sourceTop + (iVar3 >> 0x10);
              local_20[1] = 0;
            }
            piVar1 = local_1c;
            iVar5 = local_20[1];
            iVar6 = local_20[2];
            iVar7 = local_20[3];
            local_1c[0xf] = *local_20;
            local_1c[0x10] = iVar5;
            local_1c[0x11] = iVar6;
            local_1c[0x12] = iVar7;
            local_1c[0xb] = sourceLeft;
            local_1c[0xc] = sourceTop;
            local_1c[0xd] = sourceRight;
            local_1c[0xe] = sourceBottom;
            local_1c[8] = (*local_1c * local_20[1] + *local_20) * 4 + local_1c[2];
            pvVar4 = GetTexturePixels((void *)local_1c[4]);
            iVar3 = GetTextureWidth((void *)local_1c[4]);
            piVar1[10] = (int)pvVar4 + sourceLeft + iVar3 * sourceTop;
            iVar3 = GetTextureWidth((void *)local_1c[4]);
            piVar1 = local_1c;
            iVar3 = sourceTop * iVar3 + sourceLeft;
            pvVar4 = GetTexturePixels((void *)local_1c[4]);
            piVar2 = local_1c;
            piVar1[10] = (int)pvVar4 + iVar3;
            if (local_1c[5] != 0) {
              pvVar4 = GetTexturePixels((void *)local_1c[5]);
              piVar2[9] = (int)pvVar4 + iVar3;
            }
            ScreenBlitter_SelectMode(local_1c,1);
            if (((local_1c[0x4c] ^ 1U) & 1) == 0) {
              local_78 = *(code **)(local_1c[0x4b] + *(int *)((local_1c[0x4c] >> 1) + (int)local_1c)
                                   );
            }
            else {
              local_78 = (code *)local_1c[0x4b];
            }
            (*local_78)((local_1c[0x4c] >> 1) + (int)local_1c);
          }
        }
      }
    }
  }
  return;
}


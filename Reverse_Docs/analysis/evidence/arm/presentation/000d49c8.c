// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000d49c8
// Existing name: ScreenBlitter_BlitUnscaled
// Exact native signature: void __stdcall ScreenBlitter_BlitUnscaled(void * this, int32_t x, int32_t y, int32_t * sourceRect)
// Body: 0x000d49c8..0x000d4caf
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0004bbc8", "name": "AboutDlg_Update"}, {"address": "000f8344", "name": "Dialog_BlitVisualAtPoint"}, {"address": "0005faac", "name": "GameUIDlg_DrawSmallNumber"}, {"address": "0005e570", "name": "GameUIDlg_RenderDialog"}, {"address": "0005cf24", "name": "GameUIDlg_RenderFiles"}, {"address": "00060d6c", "name": "GameUIDlg_RenderGunHud"}, {"address": "0005ddbc", "name": "GameUIDlg_RenderHideMask"}, {"address": "0005a518", "name": "GameUIDlg_RenderInteractionPrompt"}, {"address": "0005af24", "name": "GameUIDlg_RenderMap"}, {"address": "0005a6cc", "name": "GameUIDlg_RenderQte"}, {"address": "000566cc", "name": "GameUIDlg_Update"}, {"address": "000ee7f8", "name": "Lensflare_Render"}, {"address": "0004b2b8", "name": "LoadDlg_DrawSaveNumber"}, {"address": "000507f4", "name": "MainUIDlg_DrawAuthorization"}, {"address": "0002f088", "name": "Scene_SubmitRenderables"}]
// callees: [{"address": "00031ee8", "name": "GetTextureHeight"}, {"address": "00071a5c", "name": "GetTexturePixels"}, {"address": "00031f10", "name": "GetTextureWidth"}, {"address": "000d53c0", "name": "ScreenBlitter_SelectMode"}]
// refs: ["0x00031ee8", "0x00031f10", "0x00071a5c", "0x000d49fc", "0x000d4a1c", "0x000d4a4c", "0x000d4a64", "0x000d4a88", "0x000d4aa8", "0x000d4ae0", "0x000d4af8", "0x000d4b1c", "0x000d4b3c", "0x000d4b74", "0x000d4c28", "0x000d4c60", "0x000d4c8c", "0x000d53c0"]


// Unscaled blit clips negative X/Y by advancing source left/top and trims right/bottom overflow,
// then selects native loop through the blitter state. Native loop bodies establish that key
// variants skip the source transparent index while opaque variants do not; no blanket mode-0 skip
// rule exists.

void ScreenBlitter_BlitUnscaled(void *this,int32_t x,int32_t y,int32_t *sourceRect)

{
  void *pvVar1;
  int iVar2;
  code *local_58;
  int sourceLeft;
  int sourceTop;
  int sourceRight;
  int sourceBottom;
  int clippedY;
  int clippedX;
  
  if (*(int *)((int)this + 0x10) != 0) {
    if (sourceRect == (int32_t *)0x0) {
      sourceLeft = 0;
      sourceRight = GetTextureWidth(*(void **)((int)this + 0x10));
      sourceTop = 0;
      sourceBottom = GetTextureHeight(*(void **)((int)this + 0x10));
    }
    else {
      sourceLeft = *sourceRect;
      sourceTop = sourceRect[1];
      sourceRight = sourceRect[2];
      sourceBottom = sourceRect[3];
    }
    if (x < *(int *)this) {
      clippedX = x;
      if (x < 0) {
        sourceLeft = sourceLeft - x;
        clippedX = 0;
      }
      if (0 < sourceRight - sourceLeft) {
        iVar2 = (clippedX + (sourceRight - sourceLeft)) - *(int *)this;
        if (0 < iVar2) {
          sourceRight = sourceRight - iVar2;
        }
        if (y < *(int *)((int)this + 4)) {
          clippedY = y;
          if (y < 0) {
            sourceTop = sourceTop - y;
            clippedY = 0;
          }
          if (0 < sourceBottom - sourceTop) {
            iVar2 = (clippedY + (sourceBottom - sourceTop)) - *(int *)((int)this + 4);
            if (0 < iVar2) {
              sourceBottom = sourceBottom - iVar2;
            }
            *(int *)((int)this + 0x20) =
                 (clippedY * *(int *)this + clippedX) * 4 + *(int *)((int)this + 8);
            *(int *)((int)this + 0x2c) = sourceLeft;
            *(int *)((int)this + 0x30) = sourceTop;
            *(int *)((int)this + 0x34) = sourceRight;
            *(int *)((int)this + 0x38) = sourceBottom;
            iVar2 = GetTextureWidth(*(void **)((int)this + 0x10));
            iVar2 = sourceTop * iVar2 + sourceLeft;
            pvVar1 = GetTexturePixels(*(void **)((int)this + 0x10));
            *(int *)((int)this + 0x28) = (int)pvVar1 + iVar2;
            if (*(int *)((int)this + 0x14) != 0) {
              pvVar1 = GetTexturePixels(*(void **)((int)this + 0x14));
              *(int *)((int)this + 0x24) = (int)pvVar1 + iVar2;
            }
            ScreenBlitter_SelectMode(this,0);
            if (((*(uint *)((int)this + 0x130) ^ 1) & 1) == 0) {
              local_58 = *(code **)(*(int *)((int)this + 300) +
                                   *(int *)((*(int *)((int)this + 0x130) >> 1) + (int)this));
            }
            else {
              local_58 = *(code **)((int)this + 300);
            }
            (*local_58)((*(int *)((int)this + 0x130) >> 1) + (int)this);
          }
        }
      }
    }
  }
  return;
}


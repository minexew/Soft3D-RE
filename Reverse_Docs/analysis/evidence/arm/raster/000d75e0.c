// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000d75e0
// Existing name: Viewport_SetBounds
// Exact native signature: void __stdcall Viewport_SetBounds(RendererViewport * viewport, int left, int top, uint width, uint height)
// Body: 0x000d75e0..0x000d77a7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000fc8c0", "name": "Camera_Ctor"}, {"address": "000fc238", "name": "Camera_CtorDuplicate"}, {"address": "000fd41c", "name": "Camera_SetViewport"}, {"address": "000b0454", "name": "Renderer_ctor"}]
// callees: [{"address": "000111e4", "name": "FixedAdd"}, {"address": "00011608", "name": "FixedSubtract"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}]
// refs: ["0x00008000", "0x00010d60", "0x00010d98", "0x000111e4", "0x00011608"]


// Set integer viewport bounds and derived projection fields. right=left+width and
// bottom=top+height. Integer half sizes are at 0x10/0x14, fixed half sizes at 0x18/0x1c, and fixed
// centers at 0x20/0x24 are origin+halfSize-0x8000.

void Viewport_SetBounds(RendererViewport *viewport,int left,int top,uint width,uint height)

{
  int iStack_50;
  int iStack_4c;
  int local_48;
  int local_44;
  int iStack_40;
  int iStack_3c;
  int local_38;
  int local_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  uint local_28;
  int local_24;
  int local_20;
  RendererViewport *local_1c;
  
  viewport->nLeft = left;
  viewport->nRight = viewport->nLeft + width;
  viewport->nTop = top;
  viewport->nBottom = viewport->nTop + height;
  local_28 = width;
  local_24 = top;
  local_20 = left;
  local_1c = viewport;
  Fixed_Set(&uStack_2c,(width >> 1) << 0x10);
  Fixed_Copy(&local_1c->nHalfWidthFixed,&uStack_2c);
  Fixed_Set(&uStack_30,(height >> 1) << 0x10);
  Fixed_Copy(&local_1c->nHalfHeightFixed,&uStack_30);
  local_1c->nHalfWidth = local_28 >> 1;
  local_1c->nHalfHeight = height >> 1;
  Fixed_Set(&iStack_3c,local_20 << 0x10);
  local_38 = FixedAdd(&iStack_3c,&local_1c->nHalfWidthFixed);
  Fixed_Set(&iStack_40,0x8000);
  local_34 = FixedSubtract(&local_38,&iStack_40);
  Fixed_Copy(&local_1c->nCenterXFixed,&local_34);
  Fixed_Set(&iStack_4c,local_24 << 0x10);
  local_48 = FixedAdd(&iStack_4c,&local_1c->nHalfHeightFixed);
  Fixed_Set(&iStack_50,0x8000);
  local_44 = FixedSubtract(&local_48,&iStack_50);
  Fixed_Copy(&local_1c->nCenterYFixed,&local_44);
  return;
}


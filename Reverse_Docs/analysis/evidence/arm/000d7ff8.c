// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000d7ff8
// Existing name: Texture_Resize
// Exact native signature: int __stdcall Texture_Resize(Texture * this, int newWidth, int newHeight, ushort newType)
// Body: 0x000d7ff8..0x000d8187
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000b0454", "name": "Renderer_ctor"}]
// callees: [{"address": "000a7578", "name": "AllocateMemory"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "0012a0e4", "name": "GetPow2"}, {"address": "0000f298", "name": "NullLog"}, {"address": "000d8744", "name": "Texture_Reset"}]
// refs: ["0x0000f298", "0x00010d60", "0x00010d98", "0x000a7578", "0x000d8068", "0x000d8070", "0x000d8148", "0x000d817c", "0x000d8188", "0x000d8744", "0x0012a0e4", "0x00153b10", "0x0015bb10<0x000d8188"]


// Reset, then set width/height and their fixed-point forms. newType only selects bytes per pixel
// through bits 4-5 (zero means 4); it is not stored into Texture type +0x3c. Compute wrapped pixel
// size, allocate and align pixels, then store GetPow2(width).

int Texture_Resize(Texture *this,int newWidth,int newHeight,ushort newType)

{
  Texture *pTVar1;
  Texture *pTVar2;
  void *pvVar3;
  int iVar4;
  byte local_39;
  int local_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  ushort local_26;
  uint local_24;
  uint local_20;
  Texture *local_1c;
  
  local_26 = newType;
  local_24 = newHeight;
  local_20 = newWidth;
  local_1c = this;
  Texture_Reset(this);
  local_1c->dwWidth = local_20;
  local_1c->dwHeight = local_24;
  if ((int)(local_26 & 0x30) >> 4 == 0) {
    local_39 = 4;
  }
  else {
    local_39 = (byte)((int)(local_26 & 0x30) >> 4);
  }
  local_1c->bBytesPerPixel = local_39;
  Fixed_Set(&uStack_2c,local_1c->dwWidth << 0x10);
  Fixed_Copy(&local_1c->nFixedWidth,&uStack_2c);
  Fixed_Set(&uStack_30,local_1c->dwHeight << 0x10);
  Fixed_Copy(&local_1c->nFixedHeight,&uStack_30);
  pTVar1 = local_1c;
  local_1c->dwPixelSize = local_24 * local_20 * (uint)local_1c->bBytesPerPixel;
  pvVar3 = AllocateMemory(local_1c->dwPixelSize + 4);
  pTVar2 = local_1c;
  pTVar1->pPixelsAllocation = pvVar3;
  if (local_1c->pPixelsAllocation == (void *)0x0) {
    NullLog((wchar16 *)PTR_u_Texture_Create__failed_to_alloc_000d8188,local_1c->dwPixelSize + 4);
    local_34 = 4;
  }
  else {
    local_1c->pPixels = (void *)((int)local_1c->pPixelsAllocation + 3U & 0xfffffffc);
    iVar4 = GetPow2(local_1c->dwWidth);
    pTVar2->nWidthLog2 = iVar4;
    local_34 = 0;
  }
  return local_34;
}


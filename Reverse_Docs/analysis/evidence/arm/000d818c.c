// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000d818c
// Existing name: ParseStxTexture
// Exact native signature: int __stdcall ParseStxTexture(Texture * this, void * data)
// Body: 0x000d818c..0x000d849b
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0006fe50", "name": "GameEngine_LoadRegistrationData"}, {"address": "0006fa28", "name": "GameEngine_SaveRegistrationData"}, {"address": "0000dc98", "name": "MyClientSession_HandleResponse"}, {"address": "000d84a0", "name": "Texture_LoadStx"}, {"address": "000d85d4", "name": "Texture_LoadStxFile"}]
// callees: [{"address": "000a7578", "name": "AllocateMemory"}, {"address": "000a7670", "name": "CopyMemory"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "0012a0e4", "name": "GetPow2"}, {"address": "0000f298", "name": "NullLog"}]
// refs: ["0x0000f298", "0x00010d60", "0x00010d98", "0x000a7578", "0x000a7670", "0x000d8224", "0x000d822c", "0x000d82ec", "0x000d8304", "0x000d8334", "0x000d8360", "0x000d8370", "0x000d83d0", "0x000d8444", "0x000d8490", "0x000d849c", "0x0012a0e4", "0x00153b10", "0x0015bb10<0x000d849c"]


// Verified STX parser and independent palette/depth fields.
// Type bits 4–5 select 1/2/3 bytes or 4 when zero regardless of palette. Bits 6–7 select
// 64/2-byte palette entries; zero count becomes 256 and palette cursor rounds up to four bytes.
// Pixel allocation/copy is aligned and unchecked for input bounds.

int ParseStxTexture(Texture *this,void *data)

{
  Texture *pTVar1;
  void *pvVar2;
  int iVar3;
  byte local_3d;
  int local_38;
  uint local_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  short local_26;
  uint local_24;
  void *local_20;
  Texture *local_1c;
  
  local_24 = *(uint *)data;
  this->dwPaletteSize = local_24 & 0xff;
  this->wType = (ushort)(local_24 >> 8) & 0xff;
  local_26 = (short)(local_24 >> 0x10);
  if ((int)(this->wType & 0x30) >> 4 == 0) {
    local_3d = 4;
  }
  else {
    local_3d = (byte)((int)(this->wType & 0x30) >> 4);
  }
  this->bBytesPerPixel = local_3d;
  this->dwWidth = *(uint *)((int)data + 4);
  local_20 = (void *)((int)data + 0xc);
  this->dwHeight = *(uint *)((int)data + 8);
  local_1c = this;
  Fixed_Set(&uStack_2c,this->dwWidth << 0x10);
  Fixed_Copy(&local_1c->nFixedWidth,&uStack_2c);
  Fixed_Set(&uStack_30,local_1c->dwHeight << 0x10);
  Fixed_Copy(&local_1c->nFixedHeight,&uStack_30);
  pTVar1 = local_1c;
  if (local_26 < 0) {
    local_1c->bHasTransparentColor = 0;
  }
  else {
    local_1c->bHasTransparentColor = 1;
    local_1c->bTransparentColor = (byte)local_26;
  }
  if ((local_1c->wType & 0xc0) != 0) {
    if (local_1c->dwPaletteSize == 0) {
      local_1c->dwPaletteSize = 0x100;
    }
    if ((local_1c->wType & 0xc0) == 0x40) {
      local_34 = local_1c->dwPaletteSize << 6;
    }
    else {
      local_34 = local_1c->dwPaletteSize << 1;
    }
    pvVar2 = AllocateMemory(local_34 + 3 & 0xfffffffc);
    pTVar1->pPalette = pvVar2;
                    // Copy paletteBytes, then cursor advances (paletteBytes&~3) plus four when
                    // remainder is nonzero.
    CopyMemory(local_1c->pPalette,local_20,local_34);
    local_20 = (void *)((int)local_20 + (local_34 & 0xfffffffc));
    if ((local_34 & 3) != 0) {
      local_20 = (void *)((int)local_20 + 4);
    }
  }
  pTVar1 = local_1c;
  local_1c->dwPixelSize = local_1c->dwHeight * local_1c->dwWidth * (uint)local_1c->bBytesPerPixel;
  pvVar2 = AllocateMemory(local_1c->dwPixelSize + 4);
  pTVar1->pPixelsAllocation = pvVar2;
  if (local_1c->pPixelsAllocation == (void *)0x0) {
    NullLog((wchar16 *)PTR_u_Texture_Create__failed_to_alloc_000d849c,local_1c->dwPixelSize + 4);
    local_38 = 4;
  }
  else {
    local_1c->pPixels = (void *)((int)local_1c->pPixelsAllocation + 3U & 0xfffffffc);
    CopyMemory(local_1c->pPixels,local_20,local_1c->dwPixelSize);
    pTVar1 = local_1c;
    iVar3 = GetPow2(local_1c->dwWidth);
    pTVar1->nWidthLog2 = iVar3;
    local_38 = 0;
  }
  return local_38;
}


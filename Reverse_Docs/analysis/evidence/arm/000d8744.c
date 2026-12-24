// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000d8744
// Existing name: Texture_Reset
// Exact native signature: void __stdcall Texture_Reset(Texture * this)
// Body: 0x000d8744..0x000d881b
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000e1b40", "name": "TextureTarget_LoadStx"}, {"address": "000d84a0", "name": "Texture_LoadStx"}, {"address": "000d85d4", "name": "Texture_LoadStxFile"}, {"address": "000d7ff8", "name": "Texture_Resize"}]
// callees: [{"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "000a764c", "name": "FreeMemory"}]
// refs: ["0x00010d60", "0x00010d98", "0x000a764c", "0x000d8780", "0x000d87a8"]


// Free pixel allocation base +0x48 and palette +0x54 and null those base pointers. Clear width,
// height, bytes-per-pixel and fixed width/height only. Native retains aligned pixel pointer +0x4c,
// pixel size +0x40, width log2, type, palette size and transparency fields; portable clears aligned
// pointer/pixel size as a safety difference.

void Texture_Reset(Texture *this)

{
  undefined4 uStack_1c;
  undefined4 uStack_18;
  Texture *local_14;
  
  local_14 = this;
  if (this->pPixelsAllocation != (void *)0x0) {
    FreeMemory(this->pPixelsAllocation);
    local_14->pPixelsAllocation = (void *)0x0;
  }
  if (local_14->pPalette != (void *)0x0) {
    FreeMemory(local_14->pPalette);
    local_14->pPalette = (void *)0x0;
  }
  local_14->dwWidth = 0;
  local_14->dwHeight = 0;
  local_14->bBytesPerPixel = 0;
  Fixed_Set(&uStack_18,0);
  Fixed_Copy(&local_14->nFixedWidth,&uStack_18);
  Fixed_Set(&uStack_1c,0);
  Fixed_Copy(&local_14->nFixedHeight,&uStack_1c);
  return;
}


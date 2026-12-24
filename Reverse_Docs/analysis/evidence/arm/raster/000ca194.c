// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000ca194
// Existing name: Raster_SetTexture
// Exact native signature: undefined __stdcall Raster_SetTexture(int param_1, void * param_2)
// Body: 0x000ca194..0x000ca277
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0003e344", "name": "Renderer_SetTexture"}]
// callees: [{"address": "00031ee8", "name": "GetTextureHeight"}, {"address": "00031f10", "name": "GetTextureWidth"}, {"address": "000cf194", "name": "GetTextureWidthShift"}]
// refs: ["0x00031ee8", "0x00031f10", "0x000ca270", "0x000cf194"]


// Store the texture pointer and cache (width-1)<<16, (height-1)<<16 and width shift. This body does
// not set Raster texture-enable +0x1e4d; the separate setter is 0xb5918.

void Raster_SetTexture(int param_1,void *param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  *(void **)(param_1 + 0x1a6c) = param_2;
  if (*(int *)(param_1 + 0x1a6c) != 0) {
    iVar1 = GetTextureWidth(param_2);
    *(int *)(param_1 + 0x1db4) = iVar1 + -1;
    iVar1 = GetTextureHeight(param_2);
    *(int *)(param_1 + 0x1db8) = iVar1 + -1;
    *(int *)(param_1 + 0x1db4) = *(int *)(param_1 + 0x1db4) << 0x10;
    *(int *)(param_1 + 0x1db8) = *(int *)(param_1 + 0x1db8) << 0x10;
    uVar2 = GetTextureWidthShift((int)param_2);
    *(undefined4 *)(param_1 + 0x1dbc) = uVar2;
  }
  return;
}


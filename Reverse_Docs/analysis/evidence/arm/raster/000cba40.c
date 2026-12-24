// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000cba40
// Existing name: Raster_PrepareClippedPolygon
// Exact native signature: undefined __stdcall Raster_PrepareClippedPolygon(int param_1)
// Body: 0x000cba40..0x000cbd33
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000d6268", "name": "Renderer_ClipPolygonAndRasterize"}]
// callees: [{"address": "000cc24c", "name": "Raster_RasterizePolygon"}, {"address": "000cbd38", "name": "Raster_SelectPolygonExtrema"}]
// refs: ["0x00000000<0x0015b654", "0x000b5a5c<0x0015b650", "0x000cba5c", "0x000cbaf4", "0x000cbb04", "0x000cbb88", "0x000cbb98", "0x000cbbc4", "0x000cbbe8", "0x000cbc30", "0x000cbc54", "0x000cbc7c", "0x000cbca4", "0x000cbccc", "0x000cbcf0", "0x000cbd34", "0x000cbd38", "0x000cc24c", "0x00153650", "0x00153654", "0x0015b650<0x000cbd34", "0x0015b654"]


void Raster_PrepareClippedPolygon(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  int local_20;
  int local_18;
  
  for (local_18 = 0; local_18 < *(int *)(param_1 + 0x50); local_18 = local_18 + 1) {
    *(int *)(local_18 * 0x34 + param_1 + 0x60) =
         *(int *)(local_18 * 0x34 + param_1 + 0x60) + *(int *)(param_1 + 0x1e58);
  }
  for (local_18 = 0; local_18 < *(int *)(param_1 + 0x50); local_18 = local_18 + 1) {
    if (*(int *)(local_18 * 0x34 + param_1 + 0x84) < 0x200) {
      *(undefined4 *)(local_18 * 0x34 + param_1 + 0x84) = 0x200;
    }
  }
  local_20 = 0;
  if (*(char *)(param_1 + 0x1e4b) != '\0') {
    local_20 = 0x32;
  }
  if (*(char *)(param_1 + 0x1e4a) != '\0') {
    local_20 = local_20 + 0x19;
  }
  if (*(char *)(param_1 + 0x1e4d) != '\0') {
    iVar1 = local_20 + 5;
    if (*(char *)(param_1 + 0x1e4e) != '\0') {
      iVar1 = local_20 + 0xf;
    }
    local_20 = iVar1;
    if (*(char *)(param_1 + 0x1e4c) != '\0') {
      local_20 = local_20 + 5;
    }
  }
  if (*(int *)(param_1 + 0x1a78) == 0) {
    if (*(int *)(param_1 + 0x1e54) == 1) {
      local_20 = local_20 + 1;
    }
    else if (*(int *)(param_1 + 0x1e54) == 2) {
      local_20 = local_20 + 2;
    }
    else if (*(int *)(param_1 + 0x1e54) == 3) {
      local_20 = local_20 + 3;
    }
  }
  else {
    local_20 = local_20 + 4;
  }
  uVar2 = *(undefined4 *)((int)(PTR_PTR_000cbd34 + local_20 * 8) + 4);
  *(undefined4 *)(param_1 + 0x1e5c) = *(undefined4 *)(PTR_PTR_000cbd34 + local_20 * 8);
  *(undefined4 *)(param_1 + 0x1e60) = uVar2;
  Raster_SelectPolygonExtrema(param_1);
  Raster_RasterizePolygon(param_1);
  return;
}


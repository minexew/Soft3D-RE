// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000ce27c
// Existing name: Raster_EmitScanline
// Exact native signature: undefined __stdcall Raster_EmitScanline(int param_1, int param_2)
// Body: 0x000ce27c..0x000ce6b7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000cc24c", "name": "Raster_RasterizePolygon"}, {"address": "000ca800", "name": "Raster_RasterizeTriangle"}]
// callees: []
// refs: ["0x000ce398", "0x000ce56c", "0x000ce698", "0x000ce6b0"]


void Raster_EmitScanline(int param_1,int param_2)

{
  int local_18;
  
  local_18 = param_2;
  do {
    **(undefined4 **)(param_1 + 0x1e34) = *(undefined4 *)(param_1 + 0x1dc0);
    *(undefined4 *)(*(int *)(param_1 + 0x1e34) + 4) = *(undefined4 *)(param_1 + 0x1e08);
    *(undefined4 *)(*(int *)(param_1 + 0x1e34) + 8) = *(undefined4 *)(param_1 + 0x1df8);
    *(undefined4 *)(*(int *)(param_1 + 0x1e34) + 0xc) = *(undefined4 *)(param_1 + 0x1dfc);
    *(undefined4 *)(*(int *)(param_1 + 0x1e34) + 0x10) = *(undefined4 *)(param_1 + 0x1e00);
    *(undefined4 *)(*(int *)(param_1 + 0x1e34) + 0x14) = *(undefined4 *)(param_1 + 0x1e04);
    if (*(int *)(*(int *)(param_1 + 0x1e34) + 0x14) < 0) {
      *(undefined4 *)(*(int *)(param_1 + 0x1e34) + 0x14) = 0;
    }
    *(int *)(param_1 + 0x1e34) = *(int *)(param_1 + 0x1e34) + 0x18;
    *(int *)(param_1 + 0x1dc4) = *(int *)(param_1 + 0x1dc4) + *(int *)(param_1 + 0x1dc8);
    if (*(int *)(param_1 + 0x1dc4) < 0) {
      *(int *)(param_1 + 0x1dc0) = *(int *)(param_1 + 0x1dc0) + *(int *)(param_1 + 0x1dd0);
      *(int *)(param_1 + 0x1e08) = *(int *)(param_1 + 0x1e08) + *(int *)(param_1 + 0x1e0c) * 4;
      *(int *)(param_1 + 0x1df8) = *(int *)(param_1 + 0x1df8) + *(int *)(param_1 + 0x1e10);
      *(int *)(param_1 + 0x1dfc) = *(int *)(param_1 + 0x1dfc) + *(int *)(param_1 + 0x1e14);
      *(int *)(param_1 + 0x1e00) = *(int *)(param_1 + 0x1e00) + *(int *)(param_1 + 0x1e18);
      *(int *)(param_1 + 0x1e04) = *(int *)(param_1 + 0x1e04) + *(int *)(param_1 + 0x1e1c);
    }
    else {
      *(int *)(param_1 + 0x1dc0) = *(int *)(param_1 + 0x1dc0) + *(int *)(param_1 + 0x1dd4);
      *(int *)(param_1 + 0x1e08) = *(int *)(param_1 + 0x1e08) + *(int *)(param_1 + 0x1e20) * 4;
      *(int *)(param_1 + 0x1df8) = *(int *)(param_1 + 0x1df8) + *(int *)(param_1 + 0x1e24);
      *(int *)(param_1 + 0x1dfc) = *(int *)(param_1 + 0x1dfc) + *(int *)(param_1 + 0x1e28);
      *(int *)(param_1 + 0x1e00) = *(int *)(param_1 + 0x1e00) + *(int *)(param_1 + 0x1e2c);
      *(int *)(param_1 + 0x1e04) = *(int *)(param_1 + 0x1e04) + *(int *)(param_1 + 0x1e30);
      *(int *)(param_1 + 0x1dc4) = *(int *)(param_1 + 0x1dc4) - *(int *)(param_1 + 0x1dcc);
    }
    local_18 = local_18 + -1;
  } while (local_18 != 0);
  return;
}


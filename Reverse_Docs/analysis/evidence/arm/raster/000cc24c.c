// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000cc24c
// Existing name: Raster_RasterizePolygon
// Exact native signature: undefined __stdcall Raster_RasterizePolygon(int param_1)
// Body: 0x000cc24c..0x000cdcb7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000cba40", "name": "Raster_PrepareClippedPolygon"}]
// callees: [{"address": "000b58ec", "name": "FixedToInt"}, {"address": "00071a5c", "name": "GetTexturePixels"}, {"address": "000ce27c", "name": "Raster_EmitScanline"}, {"address": "000ce170", "name": "Raster_SetupEdge"}]
// refs: ["0x00071a5c", "0x000b58ec", "0x000cc288", "0x000cc2ec", "0x000cc344", "0x000cc3bc", "0x000cc678", "0x000cc6a0", "0x000cc8cc", "0x000cc9b8", "0x000ccad8", "0x000ccbb8", "0x000ccbcc", "0x000ccc30", "0x000ccc88", "0x000ccd50", "0x000ccf28", "0x000ccf64", "0x000ccf90", "0x000ccfa8", "0x000cd00c", "0x000cd064", "0x000cd0dc", "0x000cd398", "0x000cd3c0", "0x000cd5ec", "0x000cd6d8", "0x000cd7f8", "0x000cd8d8", "0x000cd8ec", "0x000cd950", "0x000cd9a8", "0x000cda70", "0x000cdc48", "0x000cdc84", "0x000cdcb0", "0x000ce170", "0x000ce27c"]


void Raster_RasterizePolygon(int param_1)

{
  int iVar1;
  void *pvVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  code *local_44;
  code *local_40;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  
  if (*(int *)(param_1 + 500) < 0) {
    *(int *)(param_1 + 0x1e34) = param_1 + 0x248;
    while (*(int *)(param_1 + 0x1a8c) != *(int *)(param_1 + 0x1a90)) {
      iVar3 = *(int *)(param_1 + 0x1a8c);
      local_2c = iVar3 + -1;
      if (local_2c < 0) {
        local_2c = *(int *)(param_1 + 0x50) + -1;
      }
      *(int *)(param_1 + 0x1a8c) = *(int *)(param_1 + 0x1a8c) + -1;
      if (*(int *)(param_1 + 0x1a8c) < 0) {
        *(int *)(param_1 + 0x1a8c) = *(int *)(param_1 + 0x50) + -1;
      }
      iVar4 = *(int *)(local_2c * 0x34 + param_1 + 0x6c) - *(int *)(iVar3 * 0x34 + param_1 + 0x6c);
      if (0 < iVar4) {
        *(undefined4 *)(param_1 + 0x1dc0) = *(undefined4 *)(iVar3 * 0x34 + param_1 + 0x68);
        *(undefined4 *)(param_1 + 0x1df8) = *(undefined4 *)(iVar3 * 0x34 + param_1 + 0x60);
        *(undefined4 *)(param_1 + 0x1dfc) = *(undefined4 *)(iVar3 * 0x34 + param_1 + 0x7c);
        *(undefined4 *)(param_1 + 0x1e00) = *(undefined4 *)(iVar3 * 0x34 + param_1 + 0x80);
        iVar1 = FixedToInt((int *)(iVar3 * 0x34 + param_1 + 0x84));
        *(int *)(param_1 + 0x1e04) = iVar1;
        iVar1 = *(int *)(iVar3 * 0x34 + param_1 + 0x6c);
        iVar5 = *(int *)(param_1 + 0x220);
        iVar6 = *(int *)(param_1 + 0x1dc0);
        pvVar2 = GetTexturePixels(*(void **)(param_1 + 0x1a68));
        *(void **)(param_1 + 0x1e08) = (void *)((iVar5 * iVar1 + iVar6) * 4 + (int)pvVar2);
        if (iVar4 == 1) {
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
        }
        else {
          Raster_SetupEdge(param_1,*(int *)(iVar3 * 0x34 + param_1 + 0x68),
                           *(int *)(iVar3 * 0x34 + param_1 + 0x6c),
                           *(int *)(local_2c * 0x34 + param_1 + 0x68),
                           *(int *)(local_2c * 0x34 + param_1 + 0x6c));
          *(int *)(param_1 + 0x1e0c) = *(int *)(param_1 + 0x220) + *(int *)(param_1 + 0x1dd0);
          *(int *)(param_1 + 0x1e20) = *(int *)(param_1 + 0x1e0c) + 1;
          *(int *)(param_1 + 0x1dd4) = *(int *)(param_1 + 0x1dd0) + 1;
          if (*(int *)(param_1 + 0x1dd0) == 1) {
            *(int *)(param_1 + 0x1e10) = *(int *)(param_1 + 0x1de8) + *(int *)(param_1 + 0x1dd8);
            *(int *)(param_1 + 0x1e14) = *(int *)(param_1 + 0x1dec) + *(int *)(param_1 + 0x1ddc);
            *(int *)(param_1 + 0x1e18) = *(int *)(param_1 + 0x1df0) + *(int *)(param_1 + 0x1de0);
            *(int *)(param_1 + 0x1e1c) = *(int *)(param_1 + 0x1df4) + *(int *)(param_1 + 0x1de4);
          }
          else if (*(int *)(param_1 + 0x1dd0) == -1) {
            *(int *)(param_1 + 0x1e10) = *(int *)(param_1 + 0x1de8) - *(int *)(param_1 + 0x1dd8);
            *(int *)(param_1 + 0x1e14) = *(int *)(param_1 + 0x1dec) - *(int *)(param_1 + 0x1ddc);
            *(int *)(param_1 + 0x1e18) = *(int *)(param_1 + 0x1df0) - *(int *)(param_1 + 0x1de0);
            *(int *)(param_1 + 0x1e1c) = *(int *)(param_1 + 0x1df4) - *(int *)(param_1 + 0x1de4);
          }
          else {
            *(int *)(param_1 + 0x1e10) =
                 *(int *)(param_1 + 0x1de8) +
                 *(int *)(param_1 + 0x1dd0) * *(int *)(param_1 + 0x1dd8);
            *(int *)(param_1 + 0x1e14) =
                 *(int *)(param_1 + 0x1dec) +
                 *(int *)(param_1 + 0x1dd0) * *(int *)(param_1 + 0x1ddc);
            *(int *)(param_1 + 0x1e18) =
                 *(int *)(param_1 + 0x1df0) +
                 *(int *)(param_1 + 0x1dd0) * *(int *)(param_1 + 0x1de0);
            *(int *)(param_1 + 0x1e1c) =
                 *(int *)(param_1 + 0x1df4) +
                 *(int *)(param_1 + 0x1dd0) * *(int *)(param_1 + 0x1de4);
          }
          *(int *)(param_1 + 0x1e24) = *(int *)(param_1 + 0x1e10) + *(int *)(param_1 + 0x1dd8);
          *(int *)(param_1 + 0x1e28) = *(int *)(param_1 + 0x1e14) + *(int *)(param_1 + 0x1ddc);
          *(int *)(param_1 + 0x1e2c) = *(int *)(param_1 + 0x1e18) + *(int *)(param_1 + 0x1de0);
          *(int *)(param_1 + 0x1e30) = *(int *)(param_1 + 0x1e1c) + *(int *)(param_1 + 0x1de4);
          Raster_EmitScanline(param_1,iVar4);
        }
      }
    }
    local_30 = 0;
    local_34 = *(undefined4 *)(param_1 + 0x248);
    while (*(int *)(param_1 + 0x1a94) != *(int *)(param_1 + 0x1a98)) {
      iVar3 = *(int *)(param_1 + 0x1a94);
      local_2c = iVar3 + 1;
      if (*(int *)(param_1 + 0x50) <= local_2c) {
        local_2c = 0;
      }
      *(int *)(param_1 + 0x1a94) = *(int *)(param_1 + 0x1a94) + 1;
      if (*(int *)(param_1 + 0x50) <= *(int *)(param_1 + 0x1a94)) {
        *(undefined4 *)(param_1 + 0x1a94) = 0;
      }
      iVar4 = local_30 * 0x18;
      *(int *)(local_30 * 0x18 + param_1 + 0x248) = local_34;
      iVar1 = *(int *)(local_2c * 0x34 + param_1 + 0x6c) - *(int *)(iVar3 * 0x34 + param_1 + 0x6c);
      if (0 < iVar1) {
        local_30 = local_30 + iVar1;
        *(undefined4 *)(param_1 + 0x1dc0) = *(undefined4 *)(iVar3 * 0x34 + param_1 + 0x68);
        Raster_SetupEdge(param_1,*(int *)(iVar3 * 0x34 + param_1 + 0x68),
                         *(int *)(iVar3 * 0x34 + param_1 + 0x6c),
                         *(int *)(local_2c * 0x34 + param_1 + 0x68),
                         *(int *)(local_2c * 0x34 + param_1 + 0x6c));
        *(int *)(param_1 + 0x1dd4) = *(int *)(param_1 + 0x1dd0) + 1;
        local_34 = *(undefined4 *)(local_30 * 0x18 + param_1 + 0x248);
        *(undefined4 *)(local_30 * 0x18 + param_1 + 0x248) = 0xfffe7961;
        if (((*(uint *)(param_1 + 0x1e60) ^ 1) & 1) == 0) {
          local_40 = *(code **)(*(int *)(param_1 + 0x1e5c) +
                               *(int *)((*(int *)(param_1 + 0x1e60) >> 1) + param_1));
        }
        else {
          local_40 = *(code **)(param_1 + 0x1e5c);
        }
        (*local_40)((*(int *)(param_1 + 0x1e60) >> 1) + param_1,iVar4 + param_1 + 0x248);
      }
    }
  }
  else {
    *(int *)(param_1 + 0x1e34) = param_1 + 0x248;
    while (*(int *)(param_1 + 0x1a8c) != *(int *)(param_1 + 0x1a90)) {
      iVar3 = *(int *)(param_1 + 0x1a8c);
      local_38 = iVar3 + 1;
      if (*(int *)(param_1 + 0x50) <= local_38) {
        local_38 = 0;
      }
      *(int *)(param_1 + 0x1a8c) = *(int *)(param_1 + 0x1a8c) + 1;
      if (*(int *)(param_1 + 0x50) <= *(int *)(param_1 + 0x1a8c)) {
        *(undefined4 *)(param_1 + 0x1a8c) = 0;
      }
      iVar4 = *(int *)(local_38 * 0x34 + param_1 + 0x6c) - *(int *)(iVar3 * 0x34 + param_1 + 0x6c);
      if (0 < iVar4) {
        *(undefined4 *)(param_1 + 0x1dc0) = *(undefined4 *)(iVar3 * 0x34 + param_1 + 0x68);
        *(undefined4 *)(param_1 + 0x1df8) = *(undefined4 *)(iVar3 * 0x34 + param_1 + 0x60);
        *(undefined4 *)(param_1 + 0x1dfc) = *(undefined4 *)(iVar3 * 0x34 + param_1 + 0x7c);
        *(undefined4 *)(param_1 + 0x1e00) = *(undefined4 *)(iVar3 * 0x34 + param_1 + 0x80);
        iVar1 = FixedToInt((int *)(iVar3 * 0x34 + param_1 + 0x84));
        *(int *)(param_1 + 0x1e04) = iVar1;
        iVar1 = *(int *)(iVar3 * 0x34 + param_1 + 0x6c);
        iVar5 = *(int *)(param_1 + 0x220);
        iVar6 = *(int *)(param_1 + 0x1dc0);
        pvVar2 = GetTexturePixels(*(void **)(param_1 + 0x1a68));
        *(void **)(param_1 + 0x1e08) = (void *)((iVar5 * iVar1 + iVar6) * 4 + (int)pvVar2);
        if (iVar4 == 1) {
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
        }
        else {
          Raster_SetupEdge(param_1,*(int *)(iVar3 * 0x34 + param_1 + 0x68),
                           *(int *)(iVar3 * 0x34 + param_1 + 0x6c),
                           *(int *)(local_38 * 0x34 + param_1 + 0x68),
                           *(int *)(local_38 * 0x34 + param_1 + 0x6c));
          *(int *)(param_1 + 0x1e0c) = *(int *)(param_1 + 0x220) + *(int *)(param_1 + 0x1dd0);
          *(int *)(param_1 + 0x1e20) = *(int *)(param_1 + 0x1e0c) + 1;
          *(int *)(param_1 + 0x1dd4) = *(int *)(param_1 + 0x1dd0) + 1;
          if (*(int *)(param_1 + 0x1dd0) == 1) {
            *(int *)(param_1 + 0x1e10) = *(int *)(param_1 + 0x1de8) + *(int *)(param_1 + 0x1dd8);
            *(int *)(param_1 + 0x1e14) = *(int *)(param_1 + 0x1dec) + *(int *)(param_1 + 0x1ddc);
            *(int *)(param_1 + 0x1e18) = *(int *)(param_1 + 0x1df0) + *(int *)(param_1 + 0x1de0);
            *(int *)(param_1 + 0x1e1c) = *(int *)(param_1 + 0x1df4) + *(int *)(param_1 + 0x1de4);
          }
          else if (*(int *)(param_1 + 0x1dd0) == -1) {
            *(int *)(param_1 + 0x1e10) = *(int *)(param_1 + 0x1de8) - *(int *)(param_1 + 0x1dd8);
            *(int *)(param_1 + 0x1e14) = *(int *)(param_1 + 0x1dec) - *(int *)(param_1 + 0x1ddc);
            *(int *)(param_1 + 0x1e18) = *(int *)(param_1 + 0x1df0) - *(int *)(param_1 + 0x1de0);
            *(int *)(param_1 + 0x1e1c) = *(int *)(param_1 + 0x1df4) - *(int *)(param_1 + 0x1de4);
          }
          else {
            *(int *)(param_1 + 0x1e10) =
                 *(int *)(param_1 + 0x1de8) +
                 *(int *)(param_1 + 0x1dd0) * *(int *)(param_1 + 0x1dd8);
            *(int *)(param_1 + 0x1e14) =
                 *(int *)(param_1 + 0x1dec) +
                 *(int *)(param_1 + 0x1dd0) * *(int *)(param_1 + 0x1ddc);
            *(int *)(param_1 + 0x1e18) =
                 *(int *)(param_1 + 0x1df0) +
                 *(int *)(param_1 + 0x1dd0) * *(int *)(param_1 + 0x1de0);
            *(int *)(param_1 + 0x1e1c) =
                 *(int *)(param_1 + 0x1df4) +
                 *(int *)(param_1 + 0x1dd0) * *(int *)(param_1 + 0x1de4);
          }
          *(int *)(param_1 + 0x1e24) = *(int *)(param_1 + 0x1e10) + *(int *)(param_1 + 0x1dd8);
          *(int *)(param_1 + 0x1e28) = *(int *)(param_1 + 0x1e14) + *(int *)(param_1 + 0x1ddc);
          *(int *)(param_1 + 0x1e2c) = *(int *)(param_1 + 0x1e18) + *(int *)(param_1 + 0x1de0);
          *(int *)(param_1 + 0x1e30) = *(int *)(param_1 + 0x1e1c) + *(int *)(param_1 + 0x1de4);
          Raster_EmitScanline(param_1,iVar4);
        }
      }
    }
    local_34 = 0;
    local_30 = *(undefined4 *)(param_1 + 0x248);
    while (*(int *)(param_1 + 0x1a94) != *(int *)(param_1 + 0x1a98)) {
      iVar3 = *(int *)(param_1 + 0x1a94);
      local_38 = iVar3 + -1;
      if (local_38 < 0) {
        local_38 = *(int *)(param_1 + 0x50) + -1;
      }
      *(int *)(param_1 + 0x1a94) = *(int *)(param_1 + 0x1a94) + -1;
      if (*(int *)(param_1 + 0x1a94) < 0) {
        *(int *)(param_1 + 0x1a94) = *(int *)(param_1 + 0x50) + -1;
      }
      iVar4 = local_34 * 0x18;
      *(int *)(local_34 * 0x18 + param_1 + 0x248) = local_30;
      iVar1 = *(int *)(local_38 * 0x34 + param_1 + 0x6c) - *(int *)(iVar3 * 0x34 + param_1 + 0x6c);
      if (0 < iVar1) {
        local_34 = local_34 + iVar1;
        *(undefined4 *)(param_1 + 0x1dc0) = *(undefined4 *)(iVar3 * 0x34 + param_1 + 0x68);
        Raster_SetupEdge(param_1,*(int *)(iVar3 * 0x34 + param_1 + 0x68),
                         *(int *)(iVar3 * 0x34 + param_1 + 0x6c),
                         *(int *)(local_38 * 0x34 + param_1 + 0x68),
                         *(int *)(local_38 * 0x34 + param_1 + 0x6c));
        *(int *)(param_1 + 0x1dd4) = *(int *)(param_1 + 0x1dd0) + 1;
        local_30 = *(undefined4 *)(local_34 * 0x18 + param_1 + 0x248);
        *(undefined4 *)(local_34 * 0x18 + param_1 + 0x248) = 0xfffe7961;
        if (((*(uint *)(param_1 + 0x1e60) ^ 1) & 1) == 0) {
          local_44 = *(code **)(*(int *)(param_1 + 0x1e5c) +
                               *(int *)((*(int *)(param_1 + 0x1e60) >> 1) + param_1));
        }
        else {
          local_44 = *(code **)(param_1 + 0x1e5c);
        }
        (*local_44)((*(int *)(param_1 + 0x1e60) >> 1) + param_1,iVar4 + param_1 + 0x248);
      }
    }
  }
  return;
}


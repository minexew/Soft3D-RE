// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000ce170
// Existing name: Raster_SetupEdge
// Exact native signature: undefined __stdcall Raster_SetupEdge(int param_1, int param_2, int param_3, int param_4, int param_5)
// Body: 0x000ce170..0x000ce27b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000cc24c", "name": "Raster_RasterizePolygon"}, {"address": "000ca800", "name": "Raster_RasterizeTriangle"}]
// callees: [{"address": "000b58ec", "name": "FixedToInt"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "00011348", "name": "Fixed_Zero"}, {"address": "000c93ac", "name": "Raster_ComputeEdgeStep"}]
// refs: ["0x00010d60", "0x00010d98", "0x00011348", "0x000b58ec", "0x000c93ac"]


void Raster_SetupEdge(int param_1,int param_2,int param_3,int param_4,int param_5)

{
  int iVar1;
  int iVar2;
  undefined4 uStack_44;
  undefined4 auStack_40 [2];
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  
  local_28 = param_4;
  local_24 = param_3;
  local_20 = param_2;
  local_1c = param_1;
  Fixed_Zero(&local_2c);
  Fixed_Zero(&local_30);
  *(undefined4 *)(local_1c + 0x1dc4) = 0xffffffff;
  local_34 = local_28 - local_20;
  local_38 = param_5 - local_24;
  Fixed_Set(auStack_40,local_34 * 0x10000);
  Fixed_Copy(&local_2c,auStack_40);
  Fixed_Set(&uStack_44,local_38 << 0x10);
  Fixed_Copy(&local_30,&uStack_44);
  Raster_ComputeEdgeStep
            (local_1c,local_2c,local_30,(int *)(local_1c + 0x1dd0),(int *)(local_1c + 0x1dc8));
  iVar1 = local_1c;
  iVar2 = FixedToInt(&local_30);
  *(int *)(iVar1 + 0x1dcc) = iVar2;
  return;
}


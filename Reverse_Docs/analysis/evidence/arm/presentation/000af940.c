// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000af940
// Existing name: FogShader_BuildColorTable
// Exact native signature: undefined __stdcall FogShader_BuildColorTable(int param_1)
// Body: 0x000af940..0x000afb0b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000aeff4", "name": "FogShader_Ctor"}, {"address": "000aeee4", "name": "FogShader_CtorDuplicate"}, {"address": "000af358", "name": "FogShader_SetFog"}]
// callees: [{"address": "0001dda4", "name": "PackRgb565"}, {"address": "0013a21c", "name": "memcpy"}]
// refs: ["0x0001dda4", "0x000af9a4", "0x000af9b8", "0x000af9cc", "0x000af9e0", "0x000afad4", "0x000afae4", "0x000afaf4", "0x000afb04", "0x0013a21c"]


void FogShader_BuildColorTable(int param_1)

{
  byte abStack_48 [12];
  int local_3c;
  int local_38;
  int local_34;
  uint local_30;
  int local_2c;
  int local_28;
  int local_24;
  uint local_20;
  uint local_1c;
  uint local_18;
  int local_14;
  
  local_18 = (uint)(*(ushort *)(param_1 + 0x32) >> 4);
  local_1c = (uint)(*(ushort *)(param_1 + 0x34) >> 4);
  local_20 = (uint)(*(ushort *)(param_1 + 0x36) >> 4);
  local_14 = param_1;
  for (local_24 = 0; local_24 < 0x10; local_24 = local_24 + 1) {
    for (local_28 = 0; local_28 < 0x10; local_28 = local_28 + 1) {
      for (local_2c = 0; local_2c < 0x10; local_2c = local_2c + 1) {
        for (local_30 = 0; (int)local_30 < 0x10; local_30 = local_30 + 1) {
          local_34 = local_28 * local_24 + (0x10 - local_24) * local_18;
          local_38 = local_2c * local_24 + (0x10 - local_24) * local_1c;
          local_3c = local_30 * local_24 + (0x10 - local_24) * local_20;
          PackRgb565(abStack_48,(byte)local_34,(byte)local_38,(byte)local_3c);
          memcpy((void *)((local_24 << 0xc | local_28 << 8 | local_2c << 4 | local_30) * 2 +
                         *(int *)(local_14 + 0x20)),abStack_48,2);
        }
      }
    }
  }
  return;
}


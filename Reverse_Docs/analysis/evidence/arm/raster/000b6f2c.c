// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000b6f2c
// Existing name: Raster_InnerLoop10_LitTextureCopy
// Exact native signature: undefined __stdcall Raster_InnerLoop10_LitTextureCopy(int param_1, int * param_2)
// Body: 0x000b6f2c..0x000b7233
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "00071a5c", "name": "GetTexturePixels"}, {"address": "000c8024", "name": "Texture_GetPaletteEntry"}, {"address": "0013a21c", "name": "memcpy"}]
// refs: ["0x00071a5c", "0x000b6f5c", "0x000b7044", "0x000b7070", "0x000b721c", "0x000b722c", "0x000c8024", "0x0013a21c"]


void Raster_InnerLoop10_LitTextureCopy(int param_1,int *param_2)

{
  void *lhs;
  short sVar1;
  uint local_48 [3];
  void *local_3c;
  int local_38;
  uint local_34;
  uint local_30;
  byte local_29;
  void *local_28;
  int local_24;
  int *local_20;
  int local_1c;
  
  local_20 = param_2;
  local_1c = param_1;
  local_3c = GetTexturePixels(*(void **)(param_1 + 0x1a6c));
  for (; *local_20 != -99999; local_20 = local_20 + 6) {
    local_24 = *(int *)(local_1c + 0x1dc0) - *local_20;
    *(int *)(local_1c + 0x1dc4) = *(int *)(local_1c + 0x1dc4) + *(int *)(local_1c + 0x1dc8);
    if (*(int *)(local_1c + 0x1dc4) < 0) {
      *(int *)(local_1c + 0x1dc0) = *(int *)(local_1c + 0x1dc0) + *(int *)(local_1c + 0x1dd0);
    }
    else {
      *(int *)(local_1c + 0x1dc0) = *(int *)(local_1c + 0x1dc0) + *(int *)(local_1c + 0x1dd4);
      *(int *)(local_1c + 0x1dc4) = *(int *)(local_1c + 0x1dc4) - *(int *)(local_1c + 0x1dcc);
    }
    if (0 < local_24) {
      local_28 = (void *)local_20[1];
      local_30 = local_20[3];
      local_34 = local_20[4];
      local_38 = local_20[5];
      do {
        lhs = local_28;
        local_29 = *(byte *)((((*(uint *)(local_1c + 0x1db8) & local_34) <<
                              (*(uint *)(local_1c + 0x1dbc) & 0xff)) +
                              (*(uint *)(local_1c + 0x1db4) & local_30) >> 0x10) + (int)local_3c);
        sVar1 = Texture_GetPaletteEntry(*(int *)(local_1c + 0x1a6c),(uint)local_29,local_38 >> 8);
        local_48[0] = ((uint)(int)sVar1 >> 8 & 0xff) << 8 |
                      (int)sVar1 & 0xffU | local_48[0] & 0xffff0000;
        memcpy(lhs,local_48,2);
        local_28 = (void *)((int)local_28 + 4);
        local_30 = local_30 + *(int *)(local_1c + 0x1ddc);
        local_34 = local_34 + *(int *)(local_1c + 0x1de0);
        local_38 = local_38 + *(int *)(local_1c + 0x1de4);
        local_24 = local_24 + -1;
      } while (local_24 != 0);
    }
  }
  return;
}


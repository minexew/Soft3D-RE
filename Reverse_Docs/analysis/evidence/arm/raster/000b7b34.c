// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000b7b34
// Existing name: Raster_InnerLoop14_LitTextureDetail
// Exact native signature: undefined __stdcall Raster_InnerLoop14_LitTextureDetail(int param_1, int * param_2)
// Body: 0x000b7b34..0x000b7e6b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "00071a5c", "name": "GetTexturePixels"}, {"address": "000c80bc", "name": "ScreenBlitter_BlendSecondaryAlpha"}, {"address": "000c8024", "name": "Texture_GetPaletteEntry"}]
// refs: ["0x00071a5c", "0x000b7b7c", "0x000b7c64", "0x000b7c90", "0x000b7e54", "0x000b7e64", "0x000c8024", "0x000c80bc"]


void Raster_InnerLoop14_LitTextureDetail(int param_1,int *param_2)

{
  short sVar1;
  uint local_48 [3];
  void *local_3c;
  void *local_38;
  uint local_34;
  int local_30;
  uint local_2c;
  uint local_28;
  uint8_t local_22;
  byte local_21;
  uint16_t *local_20;
  int local_1c;
  int *local_18;
  int local_14;
  
  local_18 = param_2;
  local_14 = param_1;
  local_38 = GetTexturePixels(*(void **)(param_1 + 0x1a6c));
  local_3c = GetTexturePixels(*(void **)(local_14 + 0x1a78));
  for (; *local_18 != -99999; local_18 = local_18 + 6) {
    local_1c = *(int *)(local_14 + 0x1dc0) - *local_18;
    *(int *)(local_14 + 0x1dc4) = *(int *)(local_14 + 0x1dc4) + *(int *)(local_14 + 0x1dc8);
    if (*(int *)(local_14 + 0x1dc4) < 0) {
      *(int *)(local_14 + 0x1dc0) = *(int *)(local_14 + 0x1dc0) + *(int *)(local_14 + 0x1dd0);
    }
    else {
      *(int *)(local_14 + 0x1dc0) = *(int *)(local_14 + 0x1dc0) + *(int *)(local_14 + 0x1dd4);
      *(int *)(local_14 + 0x1dc4) = *(int *)(local_14 + 0x1dc4) - *(int *)(local_14 + 0x1dcc);
    }
    if (0 < local_1c) {
      local_20 = (uint16_t *)local_18[1];
      local_28 = local_18[3];
      local_2c = local_18[4];
      local_30 = local_18[5];
      do {
        local_34 = ((*(uint *)(local_14 + 0x1db8) & local_2c) <<
                   (*(uint *)(local_14 + 0x1dbc) & 0xff)) +
                   (*(uint *)(local_14 + 0x1db4) & local_28) >> 0x10;
        local_21 = *(byte *)(local_34 + (int)local_38);
        local_22 = *(uint8_t *)(local_34 + (int)local_3c);
        sVar1 = Texture_GetPaletteEntry(*(int *)(local_14 + 0x1a6c),(uint)local_21,local_30 >> 8);
        local_48[0] = ((uint)(int)sVar1 >> 8 & 0xff) << 8 |
                      (int)sVar1 & 0xffU | local_48[0] & 0xffff0000;
        ScreenBlitter_BlendSecondaryAlpha(local_20,(uint16_t *)local_48,local_22);
        local_20 = local_20 + 2;
        local_28 = local_28 + *(int *)(local_14 + 0x1ddc);
        local_2c = local_2c + *(int *)(local_14 + 0x1de0);
        local_30 = local_30 + *(int *)(local_14 + 0x1de4);
        local_1c = local_1c + -1;
      } while (local_1c != 0);
    }
  }
  return;
}


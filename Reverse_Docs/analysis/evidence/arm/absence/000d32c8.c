// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000d32c8
// Existing name: ScreenBlitter_UnscaledSecondary
// Exact native signature: undefined __stdcall ScreenBlitter_UnscaledSecondary(int * param_1)
// Body: 0x000d32c8..0x000d34ff
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000d4568", "name": "ScreenBlitter_Ctor"}, {"address": "000d41d8", "name": "ScreenBlitter_CtorDuplicate"}]
// callees: [{"address": "00031020", "name": "Color565_Ctor"}, {"address": "00031f10", "name": "GetTextureWidth"}, {"address": "000c80bc", "name": "ScreenBlitter_BlendSecondaryAlpha"}, {"address": "000d3e1c", "name": "ScreenBlitter_GetPaletteColor"}, {"address": "0013a21c", "name": "memcpy"}]
// refs: ["0x00031020", "0x00031f10", "0x000c80bc", "0x000d3338", "0x000d334c", "0x000d347c", "0x000d348c", "0x000d34f8", "0x000d3e1c", "0x0013a21c"]


void ScreenBlitter_UnscaledSecondary(int *param_1)

{
  byte bVar1;
  uint16_t uVar2;
  uint local_48 [3];
  int local_3c;
  int local_38;
  byte local_31;
  uint16_t auStack_30 [6];
  byte *local_24;
  int local_20;
  int local_1c;
  int local_18;
  int *local_14;
  
  local_18 = param_1[0xd] - param_1[0xb];
  local_1c = param_1[0xe] - param_1[0xc];
  local_14 = param_1;
  local_20 = GetTextureWidth((void *)param_1[4]);
  local_24 = (byte *)local_14[10];
  Color565_Ctor((undefined1 *)auStack_30);
  for (local_38 = local_1c; local_38 != 0; local_38 = local_38 + -1) {
    for (local_3c = 0; local_3c != local_18; local_3c = local_3c + 1) {
      bVar1 = *local_24;
      local_24 = local_24 + 1;
      uVar2 = ScreenBlitter_GetPaletteColor((Texture *)local_14[4],(uint)bVar1);
      local_48[0] = ((uint)(int)(short)uVar2 >> 8 & 0xff) << 8 |
                    (int)(short)uVar2 & 0xffU | local_48[0] & 0xffff0000;
      memcpy(auStack_30,local_48,2);
      local_31 = *(byte *)(local_3c + local_14[9]);
      if (1 < local_31) {
        *(uint *)(local_3c * 4 + local_14[8]) =
             *(uint *)(local_3c * 4 + local_14[8]) | local_14[0x16];
        ScreenBlitter_BlendSecondaryAlpha
                  ((uint16_t *)(local_3c * 4 + local_14[8]),auStack_30,local_31);
      }
    }
    local_14[8] = local_14[8] + *local_14 * 4;
    local_14[10] = local_14[10] + local_20;
    local_24 = (byte *)local_14[10];
    local_14[9] = local_14[9] + local_20;
  }
  return;
}


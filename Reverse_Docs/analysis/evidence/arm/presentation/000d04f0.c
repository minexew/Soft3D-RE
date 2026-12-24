// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000d04f0
// Existing name: ScreenBlitter_UnscaledBlend75Dst25Src
// Exact native signature: undefined __stdcall ScreenBlitter_UnscaledBlend75Dst25Src(int * param_1)
// Body: 0x000d04f0..0x000d06cb
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000d4568", "name": "ScreenBlitter_Ctor"}, {"address": "000d41d8", "name": "ScreenBlitter_CtorDuplicate"}]
// callees: [{"address": "00031f10", "name": "GetTextureWidth"}, {"address": "000c7d38", "name": "ScreenBlitter_Blend75Dst25Src"}, {"address": "000d3e1c", "name": "ScreenBlitter_GetPaletteColor"}]
// refs: ["0x00031f10", "0x000c7d38", "0x000d0558", "0x000d056c", "0x000d0670", "0x000d06c4", "0x000d3e1c"]


void ScreenBlitter_UnscaledBlend75Dst25Src(int *param_1)

{
  byte bVar1;
  uint16_t uVar2;
  uint local_38 [3];
  int local_2c;
  int local_28;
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
  for (local_28 = local_1c; local_28 != 0; local_28 = local_28 + -1) {
    for (local_2c = 0; local_2c != local_18; local_2c = local_2c + 1) {
      *(uint *)(local_2c * 4 + local_14[8]) = *(uint *)(local_2c * 4 + local_14[8]) | local_14[0x16]
      ;
      bVar1 = *local_24;
      local_24 = local_24 + 1;
      uVar2 = ScreenBlitter_GetPaletteColor((Texture *)local_14[4],(uint)bVar1);
      local_38[0] = ((uint)(int)(short)uVar2 >> 8 & 0xff) << 8 |
                    (int)(short)uVar2 & 0xffU | local_38[0] & 0xffff0000;
      ScreenBlitter_Blend75Dst25Src((uint16_t *)(local_2c * 4 + local_14[8]),(uint16_t *)local_38);
    }
    local_14[8] = local_14[8] + *local_14 * 4;
    local_14[10] = local_14[10] + local_20;
    local_24 = (byte *)local_14[10];
  }
  return;
}


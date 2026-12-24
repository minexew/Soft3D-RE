// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000d3500
// Existing name: ScreenBlitter_ScaledSecondary
// Exact native signature: undefined __stdcall ScreenBlitter_ScaledSecondary(int * param_1)
// Body: 0x000d3500..0x000d37bf
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000d4568", "name": "ScreenBlitter_Ctor"}, {"address": "000d41d8", "name": "ScreenBlitter_CtorDuplicate"}]
// callees: [{"address": "00031020", "name": "Color565_Ctor"}, {"address": "00013af4", "name": "FixedAddAssign"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "00071a5c", "name": "GetTexturePixels"}, {"address": "00031f10", "name": "GetTextureWidth"}, {"address": "000c80bc", "name": "ScreenBlitter_BlendSecondaryAlpha"}, {"address": "000d3e1c", "name": "ScreenBlitter_GetPaletteColor"}, {"address": "0013a21c", "name": "memcpy"}]
// refs: ["0x00010d60", "0x00010d98", "0x00013af4", "0x00031020", "0x00031f10", "0x00071a5c", "0x000c80bc", "0x000d3580", "0x000d3598", "0x000d36d0", "0x000d36f4", "0x000d37b8", "0x000d3e1c", "0x0013a21c"]


// Scaled secondary alpha: original bug compares fixed x integer offset (not source palette index)
// with transparent color. High bits are ORed before alpha blend even for alpha 0/1.

void ScreenBlitter_ScaledSecondary(int *param_1)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  uint16_t uVar4;
  int iVar5;
  void *pvVar6;
  undefined4 uStack_54;
  uint local_50 [2];
  int local_48;
  int local_44;
  uint16_t auStack_40 [6];
  int local_34;
  uint local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int *local_1c;
  
  local_20 = param_1[0x11] - param_1[0xf];
  local_24 = param_1[0x12] - param_1[0x10];
  local_1c = param_1;
  Fixed_Set(&local_28,0);
  Fixed_Set(&local_2c,local_1c[0xc] << 0x10);
  Color565_Ctor((undefined1 *)auStack_40);
  for (local_44 = 0; local_44 < local_24; local_44 = local_44 + 1) {
    for (local_48 = 0; local_48 < local_20; local_48 = local_48 + 1) {
      local_30 = local_28 >> 0x10;
      if (*(byte *)((int)local_1c + 0x19) != local_30) {
        uVar4 = ScreenBlitter_GetPaletteColor
                          ((Texture *)local_1c[4],(uint)*(byte *)(local_30 + local_1c[10]));
        local_50[0] = ((uint)(int)(short)uVar4 >> 8 & 0xff) << 8 |
                      (int)(short)uVar4 & 0xffU | local_50[0] & 0xffff0000;
        memcpy(auStack_40,local_50,2);
        *(uint *)(local_48 * 4 + local_1c[8]) =
             *(uint *)(local_48 * 4 + local_1c[8]) | local_1c[0x16];
        ScreenBlitter_BlendSecondaryAlpha
                  ((uint16_t *)(local_48 * 4 + local_1c[8]),auStack_40,
                   *(uint8_t *)(local_30 + local_1c[9]));
      }
      FixedAddAssign(&local_28,local_1c + 0x13);
    }
    local_1c[8] = local_1c[8] + *local_1c * 4;
    FixedAddAssign(&local_2c,local_1c + 0x14);
    iVar1 = local_2c >> 0x10;
    iVar5 = GetTextureWidth((void *)local_1c[4]);
    piVar2 = local_1c;
    local_34 = iVar5 * iVar1 + local_1c[0xb];
    pvVar6 = GetTexturePixels((void *)local_1c[4]);
    piVar3 = local_1c;
    piVar2[10] = (int)pvVar6 + local_34;
    pvVar6 = GetTexturePixels((void *)local_1c[5]);
    piVar3[9] = (int)pvVar6 + local_34;
    Fixed_Set(&uStack_54,0);
    Fixed_Copy(&local_28,&uStack_54);
  }
  return;
}


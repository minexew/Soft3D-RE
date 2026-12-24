// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e3f00
// Existing name: BlindShader_Render
// Exact native signature: void __stdcall BlindShader_Render(BlindShader * shader, void * source, ushort * destination)
// Body: 0x000e3f00..0x000e43ef
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "00031020", "name": "Color565_Ctor"}, {"address": "0001deac", "name": "FixedDivide"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "000b58ec", "name": "FixedToInt"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "00061d0c", "name": "PackRgb565Void"}, {"address": "000afb88", "name": "Rgb565_GetBlue"}, {"address": "000afbc8", "name": "Rgb565_GetGreen"}, {"address": "000afc14", "name": "Rgb565_GetRed"}]
// refs: ["0x00008000", "0x00010000", "0x00010d98", "0x00011158", "0x0001deac", "0x00031020", "0x00061d0c", "0x000afb88", "0x000afbc8", "0x000afc14", "0x000b58ec", "0x000e3fa4", "0x000e3fc0", "0x000e4158", "0x000e4190", "0x000e41fc", "0x000e4218", "0x000e43b0", "0x000e43e8"]


// Blind writes RGB565 through ushort destination and leaves other bytes unchanged.
// scale=1/(height-1); orientation 1 attenuates by outer Y, others by inner X. Channels wrap to 8
// bits; depth ignored.

void BlindShader_Render(BlindShader *shader,void *source,ushort *destination)

{
  int iVar1;
  int iStack_98;
  int local_94;
  int iStack_90;
  int local_8c;
  int iStack_88;
  int local_84;
  int iStack_80;
  int iStack_7c;
  int iStack_78;
  int iStack_74;
  int local_70;
  undefined2 local_6a;
  int iStack_68;
  int local_64;
  undefined2 local_5e;
  int iStack_5c;
  int local_58;
  undefined2 local_52;
  int iStack_50;
  ushort *local_4c;
  undefined2 pixel;
  int local_40;
  uint local_3c;
  uint local_38;
  int iStack_34;
  int iStack_30;
  int local_2c;
  ushort *local_28;
  ushort *local_24;
  int *input;
  BlindShader *local_1c;
  
  local_24 = destination;
  input = source;
  local_1c = shader;
  if ((shader->base).nEnabled == 1) {
    local_28 = (ushort *)
               ((shader->base).nHeight * ((shader->base).nWidth * 2 + -2) + (int)destination);
    Fixed_Set(&iStack_30,0x10000);
    Fixed_Set(&iStack_34,((local_1c->base).nHeight + -1) * 0x10000);
    local_2c = FixedDivide(&iStack_30,&iStack_34);
    for (local_38 = 0; local_38 < (uint)(local_1c->base).nHeight; local_38 = local_38 + 1) {
      for (local_3c = 0; local_3c < (uint)(local_1c->base).nWidth; local_3c = local_3c + 1) {
        local_40 = *input;
        input = input + 1;
        Color565_Ctor((undefined1 *)&pixel);
        pixel = (ushort)local_40;
        Fixed_Set(&iStack_50,local_38 << 0x10);
        local_4c = (ushort *)FixedMultiply(&iStack_50,&local_2c);
        iVar1 = Rgb565_GetRed((int)&pixel);
        Fixed_Set(&iStack_5c,iVar1 << 0x10);
        local_58 = FixedMultiply(&iStack_5c,(int *)&local_4c);
        iVar1 = FixedToInt(&local_58);
        local_52 = (undefined2)iVar1;
        iVar1 = Rgb565_GetGreen(&pixel);
        Fixed_Set(&iStack_68,iVar1 << 0x10);
        local_64 = FixedMultiply(&iStack_68,(int *)&local_4c);
        iVar1 = FixedToInt(&local_64);
        local_5e = (undefined2)iVar1;
        iVar1 = Rgb565_GetBlue((byte *)&pixel);
        Fixed_Set(&iStack_74,iVar1 << 0x10);
        local_70 = FixedMultiply(&iStack_74,(int *)&local_4c);
        iVar1 = FixedToInt(&local_70);
        local_6a = (undefined2)iVar1;
        PackRgb565Void((uint8_t *)&pixel,(uint8_t)local_52,(uint8_t)local_5e,(uint8_t)iVar1);
        *(byte *)local_28 = (byte)pixel;
        *(undefined1 *)((int)local_28 + 1) = pixel._1_1_;
        local_28 = local_28 + -(local_1c->base).nHeight;
      }
      local_28 = local_28 + (local_1c->base).nHeight * (local_1c->base).nWidth + 1;
    }
  }
  else {
    local_4c = destination + (shader->base).nHeight + -1;
    Fixed_Set(&iStack_78,0x10000);
    Fixed_Set(&iStack_7c,((local_1c->base).nHeight + -1) * 0x10000);
    local_40 = FixedDivide(&iStack_78,&iStack_7c);
    for (local_3c = 0; local_3c < (uint)(local_1c->base).nHeight; local_3c = local_3c + 1) {
      for (local_38 = 0; local_38 < (uint)(local_1c->base).nWidth; local_38 = local_38 + 1) {
        local_2c = *input;
        input = input + 1;
        Color565_Ctor((undefined1 *)&pixel);
        pixel = (ushort)local_2c;
        Fixed_Set(&iStack_80,local_3c << 0x10);
        local_28 = (ushort *)FixedMultiply(&iStack_80,&local_40);
        iVar1 = Rgb565_GetRed((int)&pixel);
        Fixed_Set(&iStack_88,iVar1 << 0x10);
        local_84 = FixedMultiply(&iStack_88,(int *)&local_28);
        iVar1 = FixedToInt(&local_84);
        local_6a = (undefined2)iVar1;
        iVar1 = Rgb565_GetGreen(&pixel);
        Fixed_Set(&iStack_90,iVar1 << 0x10);
        local_8c = FixedMultiply(&iStack_90,(int *)&local_28);
        iVar1 = FixedToInt(&local_8c);
        local_5e = (undefined2)iVar1;
        iVar1 = Rgb565_GetBlue((byte *)&pixel);
        Fixed_Set(&iStack_98,iVar1 << 0x10);
        local_94 = FixedMultiply(&iStack_98,(int *)&local_28);
        iVar1 = FixedToInt(&local_94);
        local_52 = (undefined2)iVar1;
        PackRgb565Void((uint8_t *)&pixel,(uint8_t)local_6a,(uint8_t)local_5e,(uint8_t)iVar1);
        *(byte *)local_4c = (byte)pixel;
        *(undefined1 *)((int)local_4c + 1) = pixel._1_1_;
        local_4c = local_4c + (local_1c->base).nHeight;
      }
      local_4c = local_4c + (-1 - (local_1c->base).nHeight * (local_1c->base).nWidth);
    }
  }
  return;
}


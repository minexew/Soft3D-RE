// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000cec48
// Existing name: Texture_PrepareScaledDraw
// Exact native signature: undefined __stdcall Texture_PrepareScaledDraw(int param_1)
// Body: 0x000cec48..0x000cf137
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000b446c", "name": "Renderer_RenderSprite"}]
// callees: [{"address": "0001deac", "name": "FixedDivide"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "000b58ec", "name": "FixedToInt"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "00071a5c", "name": "GetTexturePixels"}]
// refs: ["0x00010d60", "0x00010d98", "0x00011158", "0x0001deac", "0x00071a5c", "0x000b58ec", "0x000cee1c", "0x000ceea0", "0x000ceec0", "0x000cef30", "0x000cefb4", "0x000cefd4", "0x000cf130"]


void Texture_PrepareScaledDraw(int param_1)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  int iVar4;
  int iVar5;
  int iStack_60;
  int local_5c;
  int iStack_58;
  int local_54;
  int iStack_50;
  int local_4c;
  int local_48;
  int iStack_44;
  int local_40;
  int iStack_3c;
  int iStack_38;
  int local_34;
  int iStack_30;
  int iStack_2c;
  int local_28;
  int local_24;
  
  if ((((*(int *)(param_1 + 0x208) < *(int *)(param_1 + 0x220)) && (0 < *(int *)(param_1 + 0x210)))
      && (*(int *)(param_1 + 0x20c) < *(int *)(param_1 + 0x224))) && (0 < *(int *)(param_1 + 0x214))
     ) {
    local_24 = param_1;
    Fixed_Set(&iStack_2c,(*(int *)(param_1 + 0x200) - *(int *)(param_1 + 0x1f8)) * 0x10000);
    Fixed_Set(&iStack_30,(*(int *)(local_24 + 0x210) - *(int *)(local_24 + 0x208)) * 0x10000);
    local_28 = FixedDivide(&iStack_2c,&iStack_30);
    Fixed_Copy((undefined4 *)(local_24 + 0x1dac),&local_28);
    Fixed_Set(&iStack_38,(*(int *)(local_24 + 0x204) - *(int *)(local_24 + 0x1fc)) * 0x10000);
    Fixed_Set(&iStack_3c,(*(int *)(local_24 + 0x214) - *(int *)(local_24 + 0x20c)) * 0x10000);
    local_34 = FixedDivide(&iStack_38,&iStack_3c);
    Fixed_Copy((undefined4 *)(local_24 + 0x1db0),&local_34);
    iVar1 = local_24;
    if (*(int *)(local_24 + 0x208) < 0) {
      Fixed_Set(&iStack_44,*(int *)(local_24 + 0x208) << 0x10);
      local_40 = FixedMultiply(&iStack_44,(int *)(local_24 + 0x1dac));
      iVar2 = FixedToInt(&local_40);
      *(int *)(iVar1 + 0x1f8) = *(int *)(iVar1 + 0x1f8) - iVar2;
      *(undefined4 *)(local_24 + 0x208) = 0;
    }
    iVar1 = local_24;
    local_48 = *(int *)(local_24 + 0x210) - *(int *)(local_24 + 0x220);
    if (0 < local_48) {
      Fixed_Set(&iStack_50,local_48 * 0x10000);
      local_4c = FixedMultiply(&iStack_50,(int *)(local_24 + 0x1dac));
      iVar2 = FixedToInt(&local_4c);
      *(int *)(iVar1 + 0x200) = *(int *)(iVar1 + 0x200) - iVar2;
      *(undefined4 *)(local_24 + 0x210) = *(undefined4 *)(local_24 + 0x220);
    }
    iVar1 = local_24;
    if (0 < *(int *)(local_24 + 0x210) - *(int *)(local_24 + 0x208)) {
      if (*(int *)(local_24 + 0x20c) < 0) {
        Fixed_Set(&iStack_58,*(int *)(local_24 + 0x20c) << 0x10);
        local_54 = FixedMultiply(&iStack_58,(int *)(local_24 + 0x1db0));
        iVar2 = FixedToInt(&local_54);
        *(int *)(iVar1 + 0x1fc) = *(int *)(iVar1 + 0x1fc) - iVar2;
        *(undefined4 *)(local_24 + 0x20c) = 0;
      }
      iVar1 = local_24;
      local_48 = *(int *)(local_24 + 0x214) - *(int *)(local_24 + 0x224);
      if (0 < local_48) {
        Fixed_Set(&iStack_60,local_48 * 0x10000);
        local_5c = FixedMultiply(&iStack_60,(int *)(local_24 + 0x1db0));
        iVar2 = FixedToInt(&local_5c);
        *(int *)(iVar1 + 0x204) = *(int *)(iVar1 + 0x204) - iVar2;
        *(undefined4 *)(local_24 + 0x214) = *(undefined4 *)(local_24 + 0x224);
      }
      iVar1 = local_24;
      if (0 < *(int *)(local_24 + 0x214) - *(int *)(local_24 + 0x20c)) {
        iVar2 = *(int *)(local_24 + 0x20c);
        iVar4 = *(int *)(local_24 + 0x220);
        iVar5 = *(int *)(local_24 + 0x208);
        pvVar3 = GetTexturePixels(*(void **)(local_24 + 0x1a68));
        *(void **)(iVar1 + 0x1da8) = (void *)((iVar4 * iVar2 + iVar5) * 4 + (int)pvVar3);
      }
    }
  }
  return;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00123564
// Existing name: Matrix4_SetViewport
// Exact native signature: Matrix4 * __stdcall Matrix4_SetViewport(Matrix4 * output, int left, int top, uint width, uint height, int nearDistance, int farDistance)
// Body: 0x00123564..0x0012381f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000111e4", "name": "FixedAdd"}, {"address": "000116c8", "name": "FixedNegate"}, {"address": "00011608", "name": "FixedSubtract"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}]
// refs: ["0x00008000", "0x00010000", "0x00010d60", "0x00010d98", "0x000111e4", "0x00011608", "0x000116c8"]


// Viewport matrix factory. Integer half-width/height truncate before fixed conversion; m10=far-near
// unscaled, Y scale negated, origins add truncated halves.

Matrix4 * Matrix4_SetViewport(Matrix4 *output,int left,int top,uint width,uint height,
                             int nearDistance,int farDistance)

{
  undefined4 uStack_68;
  int iStack_64;
  undefined4 local_60;
  int iStack_5c;
  undefined4 local_58;
  undefined4 uStack_54;
  int local_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 local_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  int iStack_28;
  int iStack_24;
  uint local_20;
  int local_1c;
  int local_18;
  Matrix4 *local_14;
  
  local_20 = width;
  local_1c = top;
  local_18 = left;
  local_14 = output;
  Fixed_Set(&iStack_24,(width >> 1) << 0x10);
  Fixed_Set(&iStack_28,(height >> 1) << 0x10);
  Fixed_Copy(local_14->aValues,&iStack_24);
  Fixed_Set(&uStack_2c,0);
  Fixed_Copy(local_14->aValues + 1,&uStack_2c);
  Fixed_Set(&uStack_30,0);
  Fixed_Copy(local_14->aValues + 2,&uStack_30);
  Fixed_Set(&uStack_34,0);
  Fixed_Copy(local_14->aValues + 3,&uStack_34);
  Fixed_Set(&uStack_38,0);
  Fixed_Copy(local_14->aValues + 4,&uStack_38);
  local_3c = FixedNegate(&iStack_28);
  Fixed_Copy(local_14->aValues + 5,&local_3c);
  Fixed_Set(&uStack_40,0);
  Fixed_Copy(local_14->aValues + 6,&uStack_40);
  Fixed_Set(&uStack_44,0);
  Fixed_Copy(local_14->aValues + 7,&uStack_44);
  Fixed_Set(&uStack_48,0);
  Fixed_Copy(local_14->aValues + 8,&uStack_48);
  Fixed_Set(&uStack_4c,0);
  Fixed_Copy(local_14->aValues + 9,&uStack_4c);
  local_50 = FixedSubtract(&farDistance,&nearDistance);
  Fixed_Copy(local_14->aValues + 10,&local_50);
  Fixed_Set(&uStack_54,0);
  Fixed_Copy(local_14->aValues + 0xb,&uStack_54);
  Fixed_Set(&iStack_5c,local_18 << 0x10);
  local_58 = FixedAdd(&iStack_5c,&iStack_24);
  Fixed_Copy(local_14->aValues + 0xc,&local_58);
  Fixed_Set(&iStack_64,local_1c << 0x10);
  local_60 = FixedAdd(&iStack_64,&iStack_28);
  Fixed_Copy(local_14->aValues + 0xd,&local_60);
  Fixed_Copy(local_14->aValues + 0xe,&nearDistance);
  Fixed_Set(&uStack_68,0x10000);
  Fixed_Copy(local_14->aValues + 0xf,&uStack_68);
  return local_14;
}


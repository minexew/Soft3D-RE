// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0011d3f0
// Existing name: Matrix4_SetScale
// Exact native signature: undefined4 * __stdcall Matrix4_SetScale(undefined4 * param_1, undefined4 param_2, undefined4 param_3, undefined4 param_4)
// Body: 0x0011d3f0..0x0011d62b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}]
// refs: ["0x00008000", "0x00010000", "0x00010d60", "0x00010d98"]


// Matrix4 scale factory. Writes diagonal x,y,z,0x10000 and zero elsewhere.

undefined4 *
Matrix4_SetScale(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 *local_14;
  
  local_20 = param_4;
  local_1c = param_3;
  local_18 = param_2;
  local_14 = param_1;
  Fixed_Copy(param_1,&local_18);
  Fixed_Set(&uStack_24,0);
  Fixed_Copy(local_14 + 1,&uStack_24);
  Fixed_Set(&uStack_28,0);
  Fixed_Copy(local_14 + 2,&uStack_28);
  Fixed_Set(&uStack_2c,0);
  Fixed_Copy(local_14 + 3,&uStack_2c);
  Fixed_Set(&uStack_30,0);
  Fixed_Copy(local_14 + 4,&uStack_30);
  Fixed_Copy(local_14 + 5,&local_1c);
  Fixed_Set(&uStack_34,0);
  Fixed_Copy(local_14 + 6,&uStack_34);
  Fixed_Set(&uStack_38,0);
  Fixed_Copy(local_14 + 7,&uStack_38);
  Fixed_Set(&uStack_3c,0);
  Fixed_Copy(local_14 + 8,&uStack_3c);
  Fixed_Set(&uStack_40,0);
  Fixed_Copy(local_14 + 9,&uStack_40);
  Fixed_Copy(local_14 + 10,&local_20);
  Fixed_Set(&uStack_44,0);
  Fixed_Copy(local_14 + 0xb,&uStack_44);
  Fixed_Set(&uStack_48,0);
  Fixed_Copy(local_14 + 0xc,&uStack_48);
  Fixed_Set(&uStack_4c,0);
  Fixed_Copy(local_14 + 0xd,&uStack_4c);
  Fixed_Set(&uStack_50,0);
  Fixed_Copy(local_14 + 0xe,&uStack_50);
  Fixed_Set(&uStack_54,0x10000);
  Fixed_Copy(local_14 + 0xf,&uStack_54);
  return local_14;
}


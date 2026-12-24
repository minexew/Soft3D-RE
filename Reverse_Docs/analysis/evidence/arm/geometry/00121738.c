// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00121738
// Existing name: Matrix4_SetOrtho
// Exact native signature: undefined4 * __stdcall Matrix4_SetOrtho(undefined4 * param_1, int param_2, int param_3, int param_4, int param_5)
// Body: 0x00121738..0x00121a07
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "0001deac", "name": "FixedDivide"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "000116c8", "name": "FixedNegate"}, {"address": "00011608", "name": "FixedSubtract"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}]
// refs: ["0x00008000", "0x00010000", "0x00010d60", "0x00010d98", "0x00011158", "0x00011608", "0x000116c8", "0x0001deac", "0x00020000"]


// Orthographic factory: 2/width,2/height,1/(far-near), translation -near*depth, m15=1.

undefined4 * Matrix4_SetOrtho(undefined4 *param_1,int param_2,int param_3,int param_4,int param_5)

{
  undefined4 uStack_7c;
  int local_78;
  int local_74;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  int iStack_54;
  int local_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  int iStack_3c;
  int local_38;
  int local_34;
  int iStack_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  undefined4 *local_1c;
  
  local_28 = param_4;
  local_24 = param_3;
  local_20 = param_2;
  local_1c = param_1;
  Fixed_Set(&iStack_30,0x10000);
  local_34 = FixedSubtract(&param_5,&local_28);
  local_2c = FixedDivide(&iStack_30,&local_34);
  Fixed_Set(&iStack_3c,0x20000);
  local_38 = FixedDivide(&iStack_3c,&local_20);
  Fixed_Copy(local_1c,&local_38);
  Fixed_Set(&uStack_40,0);
  Fixed_Copy(local_1c + 1,&uStack_40);
  Fixed_Set(&uStack_44,0);
  Fixed_Copy(local_1c + 2,&uStack_44);
  Fixed_Set(&uStack_48,0);
  Fixed_Copy(local_1c + 3,&uStack_48);
  Fixed_Set(&uStack_4c,0);
  Fixed_Copy(local_1c + 4,&uStack_4c);
  Fixed_Set(&iStack_54,0x20000);
  local_50 = FixedDivide(&iStack_54,&local_24);
  Fixed_Copy(local_1c + 5,&local_50);
  Fixed_Set(&uStack_58,0);
  Fixed_Copy(local_1c + 6,&uStack_58);
  Fixed_Set(&uStack_5c,0);
  Fixed_Copy(local_1c + 7,&uStack_5c);
  Fixed_Set(&uStack_60,0);
  Fixed_Copy(local_1c + 8,&uStack_60);
  Fixed_Set(&uStack_64,0);
  Fixed_Copy(local_1c + 9,&uStack_64);
  Fixed_Copy(local_1c + 10,&local_2c);
  Fixed_Set(&uStack_68,0);
  Fixed_Copy(local_1c + 0xb,&uStack_68);
  Fixed_Set(&uStack_6c,0);
  Fixed_Copy(local_1c + 0xc,&uStack_6c);
  Fixed_Set(&uStack_70,0);
  Fixed_Copy(local_1c + 0xd,&uStack_70);
  local_78 = FixedNegate(&local_2c);
  local_74 = FixedMultiply(&local_78,&local_28);
  Fixed_Copy(local_1c + 0xe,&local_74);
  Fixed_Set(&uStack_7c,0x10000);
  Fixed_Copy(local_1c + 0xf,&uStack_7c);
  return local_1c;
}


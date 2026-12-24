// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000d5f2c
// Existing name: Renderer_ClipNearEdge
// Exact native signature: undefined __stdcall Renderer_ClipNearEdge(int param_1, int param_2, int param_3, int param_4)
// Body: 0x000d5f2c..0x000d6267
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000d6268", "name": "Renderer_ClipPolygonAndRasterize"}]
// callees: [{"address": "000111e4", "name": "FixedAdd"}, {"address": "0001deac", "name": "FixedDivide"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "000116c8", "name": "FixedNegate"}, {"address": "00011230", "name": "FixedShiftRight"}, {"address": "00011608", "name": "FixedSubtract"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "000d7588", "name": "Fixed_ToIntCeil"}]
// refs: ["0x00008000", "0x00010000", "0x00010d60", "0x00010d98", "0x00011158", "0x000111e4", "0x00011230", "0x00011608", "0x000116c8", "0x0001deac", "0x000d7588"]


void Renderer_ClipNearEdge(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int local_94;
  int local_90;
  int local_8c;
  int local_88;
  int local_84;
  int local_80;
  int iStack_7c;
  int local_78;
  int local_74;
  undefined4 local_70;
  int local_6c;
  int local_68;
  undefined4 local_64;
  int local_60;
  int local_5c;
  undefined4 local_58;
  undefined4 uStack_54;
  int local_50;
  int local_4c;
  undefined4 local_48;
  int local_44;
  int local_40;
  undefined4 local_3c;
  int local_38;
  int iStack_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  
  local_28 = param_4;
  local_24 = param_3;
  local_20 = param_2;
  local_1c = param_1;
  Fixed_Set(&iStack_34,0x10000);
  local_30 = FixedSubtract(&iStack_34,(int *)(local_20 + 0x10));
  local_38 = FixedSubtract((int *)(local_24 + 0x10),(int *)(local_20 + 0x10));
  local_2c = FixedDivide(&local_30,&local_38);
  local_44 = FixedSubtract((int *)(local_24 + 4),(int *)(local_20 + 4));
  local_40 = FixedMultiply(&local_44,&local_2c);
  local_3c = FixedAdd((int *)(local_20 + 4),&local_40);
  Fixed_Copy((undefined4 *)(local_28 + 4),&local_3c);
  local_50 = FixedSubtract((int *)(local_24 + 8),(int *)(local_20 + 8));
  local_4c = FixedMultiply(&local_50,&local_2c);
  local_48 = FixedAdd((int *)(local_20 + 8),&local_4c);
  Fixed_Copy((undefined4 *)(local_28 + 8),&local_48);
  Fixed_Set(&uStack_54,0x10000);
  Fixed_Copy((undefined4 *)(local_28 + 0x10),&uStack_54);
  local_60 = FixedSubtract((int *)(local_24 + 0x28),(int *)(local_20 + 0x28));
  local_5c = FixedMultiply(&local_60,&local_2c);
  local_58 = FixedAdd((int *)(local_20 + 0x28),&local_5c);
  Fixed_Copy((undefined4 *)(local_28 + 0x28),&local_58);
  local_6c = FixedSubtract((int *)(local_24 + 0x2c),(int *)(local_20 + 0x2c));
  local_68 = FixedMultiply(&local_6c,&local_2c);
  local_64 = FixedAdd((int *)(local_20 + 0x2c),&local_68);
  Fixed_Copy((undefined4 *)(local_28 + 0x2c),&local_64);
  local_78 = FixedSubtract((int *)(local_24 + 0x30),(int *)(local_20 + 0x30));
  local_74 = FixedMultiply(&local_78,&local_2c);
  local_70 = FixedAdd((int *)(local_20 + 0x30),&local_74);
  Fixed_Copy((undefined4 *)(local_28 + 0x30),&local_70);
  Fixed_Set(&iStack_7c,0x1000000);
  iVar3 = local_28;
  local_84 = FixedMultiply((int *)(local_28 + 4),(int *)(local_1c + 0x20));
  local_80 = FixedAdd(&local_84,(int *)(local_1c + 0x28));
  iVar2 = Fixed_ToIntCeil(&local_80);
  iVar1 = local_28;
  *(int *)(iVar3 + 0x14) = iVar2;
  local_90 = FixedNegate((int *)(local_28 + 8));
  local_8c = FixedMultiply(&local_90,(int *)(local_1c + 0x24));
  local_88 = FixedAdd(&local_8c,(int *)(local_1c + 0x2c));
  iVar3 = Fixed_ToIntCeil(&local_88);
  *(int *)(iVar1 + 0x18) = iVar3;
  local_94 = FixedShiftRight(&iStack_7c,0);
  Fixed_Copy((undefined4 *)(local_28 + 0xc),&local_94);
  return;
}


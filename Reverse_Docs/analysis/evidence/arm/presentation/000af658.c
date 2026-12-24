// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000af658
// Existing name: FogShader_BuildAttenuationTable
// Exact native signature: undefined __stdcall FogShader_BuildAttenuationTable(int param_1)
// Body: 0x000af658..0x000af93f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000aeff4", "name": "FogShader_Ctor"}, {"address": "000aeee4", "name": "FogShader_CtorDuplicate"}, {"address": "000af358", "name": "FogShader_SetFog"}]
// callees: [{"address": "000a7578", "name": "AllocateMemory"}, {"address": "0001151c", "name": "FixedGreater"}, {"address": "0001de6c", "name": "FixedLess"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "00011608", "name": "FixedSubtract"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "000afcb8", "name": "Fixed_GetUnsignedByte"}, {"address": "000afce8", "name": "Fixed_ReciprocalQuarter"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "00011348", "name": "Fixed_Zero"}, {"address": "000a764c", "name": "FreeMemory"}]
// refs: ["0x00008000", "0x0000f000", "0x00010000", "0x00010d60", "0x00010d98", "0x00011158", "0x00011348", "0x0001151c", "0x00011608", "0x0001de6c", "0x000a7578", "0x000a764c", "0x000af6fc", "0x000af770", "0x000af798", "0x000af7c4", "0x000af8b4", "0x000af8fc", "0x000af938", "0x000afcb8", "0x000afce8", "0x000f0000", "0x000f8000", "0x0013af70<0x0000f000"]


void FogShader_BuildAttenuationTable(int param_1)

{
  int iVar1;
  bool bVar2;
  int iVar3;
  void *pvVar4;
  uint uVar5;
  undefined4 uStack_70;
  int iStack_6c;
  undefined4 uStack_68;
  int iStack_64;
  int iStack_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int iStack_4c;
  int local_48;
  int local_44;
  int iStack_40;
  int local_3c;
  int local_38;
  int local_34;
  int iStack_30;
  int local_2c;
  int local_28;
  int iStack_24;
  int local_20;
  int local_1c;
  
  local_1c = param_1;
  local_20 = FixedSubtract((int *)(param_1 + 0x28),(int *)(param_1 + 0x24));
  Fixed_Set(&iStack_24,0xf000);
  iVar1 = local_1c;
  local_2c = FixedMultiply(&iStack_24,&local_20);
  local_28 = FixedSubtract((int *)(local_1c + 0x28),&local_2c);
  iVar3 = Fixed_ReciprocalQuarter(&local_28);
  *(int *)(iVar1 + 0x14) = iVar3;
  if (0xffff < *(int *)(local_1c + 0x14)) {
    *(undefined4 *)(local_1c + 0x14) = 0xffff;
  }
  Fixed_Set(&iStack_30,0x1000);
  iVar1 = local_1c;
  local_38 = FixedMultiply(&iStack_30,&local_20);
  local_34 = FixedSubtract((int *)(local_1c + 0x28),&local_38);
  iVar3 = Fixed_ReciprocalQuarter(&local_34);
  *(int *)(iVar1 + 0x18) = iVar3;
  local_3c = *(int *)(local_1c + 0x14) - *(int *)(local_1c + 0x18);
  if (0 < local_3c) {
    if (*(int *)(local_1c + 0x1c) != 0) {
      FreeMemory(*(void **)(local_1c + 0x1c));
      *(undefined4 *)(local_1c + 0x1c) = 0;
    }
    iVar1 = local_1c;
    pvVar4 = AllocateMemory(local_3c + 3U & 0xfffffffc);
    *(void **)(iVar1 + 0x1c) = pvVar4;
    Fixed_Zero(&iStack_40);
    for (local_44 = *(int *)(local_1c + 0x18); local_44 < *(int *)(local_1c + 0x14);
        local_44 = local_44 + 1) {
      Fixed_Set(&iStack_4c,local_44);
      local_48 = Fixed_ReciprocalQuarter(&iStack_4c);
      local_58 = FixedSubtract((int *)(local_1c + 0x28),&local_48);
      local_5c = Fixed_ReciprocalQuarter(&local_20);
      local_54 = FixedMultiply(&local_58,&local_5c);
      Fixed_Set(&iStack_60,0x100000);
      local_50 = FixedMultiply(&local_54,&iStack_60);
      Fixed_Copy(&iStack_40,&local_50);
      Fixed_Set(&iStack_64,0x10000);
      bVar2 = FixedLess(&iStack_40,&iStack_64);
      if (bVar2) {
        Fixed_Set(&uStack_68,0x10000);
        Fixed_Copy(&iStack_40,&uStack_68);
      }
      else {
        Fixed_Set(&iStack_6c,0xf0000);
        bVar2 = FixedGreater(&iStack_40,&iStack_6c);
        if (bVar2) {
          Fixed_Set(&uStack_70,0xf0000);
          Fixed_Copy(&iStack_40,&uStack_70);
        }
      }
      uVar5 = Fixed_GetUnsignedByte(&iStack_40);
      *(char *)((local_44 - *(int *)(local_1c + 0x18)) + *(int *)(local_1c + 0x1c)) = (char)uVar5;
    }
  }
  return;
}


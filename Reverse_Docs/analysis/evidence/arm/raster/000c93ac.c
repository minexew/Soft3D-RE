// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000c93ac
// Existing name: Raster_ComputeEdgeStep
// Exact native signature: undefined __stdcall Raster_ComputeEdgeStep(undefined4 param_1, int param_2, int param_3, int * param_4, int * param_5)
// Body: 0x000c93ac..0x000c9557
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000ce170", "name": "Raster_SetupEdge"}]
// callees: [{"address": "0001deac", "name": "FixedDivide"}, {"address": "00013ab4", "name": "FixedGreaterEqual"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "000116c8", "name": "FixedNegate"}, {"address": "00011608", "name": "FixedSubtract"}, {"address": "000b58ec", "name": "FixedToInt"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "000cf168", "name": "Fixed_ToIntDuplicate"}]
// refs: ["0x00010d98", "0x00011158", "0x00011608", "0x000116c8", "0x00013ab4", "0x0001deac", "0x000b58ec", "0x000c9474", "0x000c9550", "0x000cf168"]


void Raster_ComputeEdgeStep(undefined4 param_1,int param_2,int param_3,int *param_4,int *param_5)

{
  bool bVar1;
  int iVar2;
  int iStack_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int iStack_40;
  int local_3c;
  int local_38;
  int local_34;
  int iStack_30;
  int local_2c;
  int *local_28;
  int local_24;
  int local_20;
  undefined4 local_1c;
  
  local_28 = param_4;
  local_24 = param_3;
  local_20 = param_2;
  local_1c = param_1;
  Fixed_Set(&iStack_30,0);
  bVar1 = FixedGreaterEqual(&local_20,&iStack_30);
  if (bVar1) {
    local_34 = FixedDivide(&local_20,&local_24);
    local_2c = Fixed_ToIntDuplicate(&local_34);
    *local_28 = local_2c;
    Fixed_Set(&iStack_40,local_2c << 0x10);
    local_3c = FixedMultiply(&iStack_40,&local_24);
    local_38 = FixedSubtract(&local_20,&local_3c);
    iVar2 = Fixed_ToIntDuplicate(&local_38);
    *param_5 = iVar2;
  }
  else {
    local_48 = FixedNegate(&local_20);
    local_44 = FixedDivide(&local_48,&local_24);
    local_2c = Fixed_ToIntDuplicate(&local_44);
    *local_28 = -local_2c;
    local_50 = FixedNegate(&local_20);
    Fixed_Set(&iStack_58,local_2c << 0x10);
    local_54 = FixedMultiply(&iStack_58,&local_24);
    local_4c = FixedSubtract(&local_50,&local_54);
    iVar2 = Fixed_ToIntDuplicate(&local_4c);
    *param_5 = iVar2;
    if (*param_5 != 0) {
      *local_28 = *local_28 + -1;
      iVar2 = FixedToInt(&local_24);
      *param_5 = iVar2 - *param_5;
    }
  }
  return;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000aeff4
// Existing name: FogShader_Ctor
// Exact native signature: undefined4 * __stdcall FogShader_Ctor(undefined4 * param_1, undefined4 * param_2)
// Body: 0x000aeff4..0x000af0ff
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000c98c8", "name": "Raster_Ctor"}, {"address": "000c9558", "name": "Raster_CtorDuplicate"}]
// callees: [{"address": "000a7578", "name": "AllocateMemory"}, {"address": "000aeb30", "name": "BasicShader_Ctor"}, {"address": "00031020", "name": "Color565_Ctor"}, {"address": "0006dedc", "name": "FixedVec2_ZeroDuplicate"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "000af658", "name": "FogShader_BuildAttenuationTable"}, {"address": "000af940", "name": "FogShader_BuildColorTable"}]
// refs: ["0x00008000", "0x00010000", "0x00010d60", "0x00010d98", "0x00020000", "0x00031020", "0x0006dedc", "0x000a7578", "0x000aeb30", "0x000af100", "0x000af1c8<0x0015b420", "0x000af658", "0x000af940", "0x00153420", "0x0015b420<0x000af100"]


undefined4 * FogShader_Ctor(undefined4 *param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  void *pvVar2;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 *local_20;
  undefined4 *local_1c;
  
  local_20 = param_2;
  local_1c = param_1;
  BasicShader_Ctor(param_1,param_2);
  *local_1c = PTR_vtable_FogShader_functions_000af100;
  local_1c[7] = 0;
  local_1c[8] = 0;
  FixedVec2_ZeroDuplicate(local_1c + 9);
  Color565_Ctor((undefined1 *)(local_1c + 0xc));
  Fixed_Set(&uStack_24,0x10000);
  Fixed_Copy(local_1c + 9,&uStack_24);
  Fixed_Set(&uStack_28,0x8c0000);
  Fixed_Copy(local_1c + 10,&uStack_28);
  puVar1 = local_1c;
  local_1c[0xb] = 0;
  pvVar2 = AllocateMemory(0x20000);
  puVar1[8] = pvVar2;
  FogShader_BuildAttenuationTable((int)local_1c);
  FogShader_BuildColorTable((int)local_1c);
  return local_1c;
}


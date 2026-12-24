// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000aeb30
// Existing name: BasicShader_Ctor
// Exact native signature: undefined4 * __stdcall BasicShader_Ctor(undefined4 * param_1, undefined4 * param_2)
// Body: 0x000aeb30..0x000aebbb
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00030f98", "name": "BlindShader_Ctor"}, {"address": "000e32f0", "name": "FadeShader_Ctor"}, {"address": "000e3270", "name": "FadeShader_CtorDuplicate"}, {"address": "000aeff4", "name": "FogShader_Ctor"}, {"address": "000aeee4", "name": "FogShader_CtorDuplicate"}, {"address": "00030fdc", "name": "GrayShader_Ctor"}, {"address": "000e3908", "name": "InkShader_Ctor"}, {"address": "000e3830", "name": "InkShader_CtorDuplicate"}, {"address": "000e2710", "name": "MotionBlurShader_Ctor"}, {"address": "000e2680", "name": "MotionBlurShader_CtorDuplicate"}, {"address": "00030f30", "name": "TwistShader_Ctor"}]
// callees: [{"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00011348", "name": "Fixed_Zero"}, {"address": "000afb0c", "name": "ScreenDescriptor_GetAspectRatio"}, {"address": "00031e98", "name": "ScreenDescriptor_GetHeight"}, {"address": "00031ec0", "name": "ScreenDescriptor_GetWidth"}]
// refs: ["0x00010d60", "0x00011348", "0x00031e98", "0x00031ec0", "0x000aebbc", "0x000afb0c", "0x000afd88<0x0015b438", "0x00153438", "0x0015b438<0x000aebbc"]


undefined4 * BasicShader_Ctor(undefined4 *param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int local_24;
  undefined4 *local_20;
  undefined4 *local_1c;
  
  *param_1 = PTR_vtable_BasicShader_functions_000aebbc;
  local_20 = param_2;
  local_1c = param_1;
  Fixed_Zero(param_1 + 3);
  puVar1 = local_1c;
  uVar3 = ScreenDescriptor_GetWidth(local_20);
  puVar2 = local_1c;
  puVar1[1] = uVar3;
  uVar3 = ScreenDescriptor_GetHeight((int)local_20);
  puVar2[2] = uVar3;
  local_24 = ScreenDescriptor_GetAspectRatio(local_20);
  Fixed_Copy(local_1c + 3,&local_24);
  local_1c[4] = 1;
  return local_1c;
}


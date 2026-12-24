// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000f3f40
// Existing name: DialogManager_Ctor
// Exact native signature: undefined4 * __stdcall DialogManager_Ctor(undefined4 * param_1, undefined4 * param_2)
// Body: 0x000f3f40..0x000f40fb
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0006e148", "name": "GameEngine_CtorDuplicate"}, {"address": "0006e4dc", "name": "GameEngine_ctor"}]
// callees: [{"address": "000f6de0", "name": "DialogResourcePointerVector_Ctor"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00011348", "name": "Fixed_Zero"}, {"address": "00028e24", "name": "Renderable_Ctor"}, {"address": "0000f258", "name": "S3dBase_Ctor"}, {"address": "0000f21c", "name": "S3dIO_Ctor"}, {"address": "0000f1b4", "name": "S3dLog_Ctor"}, {"address": "000afb0c", "name": "ScreenDescriptor_GetAspectRatio"}, {"address": "00031e98", "name": "ScreenDescriptor_GetHeight"}, {"address": "00031ec0", "name": "ScreenDescriptor_GetWidth"}]
// refs: ["0x0000f1b4", "0x0000f21c", "0x0000f258", "0x00010d60", "0x00011348", "0x00028e24", "0x00031e98", "0x00031ec0", "0x000afb0c", "0x000f40fc", "0x000f4100", "0x000f4240<0x0015dbb0", "0x000f6d14<0x0015dbcc", "0x000f6de0", "0x00155bb0", "0x00155bcc", "0x0015dbb0<0x000f40fc", "0x0015dbcc<0x000f4100"]


undefined4 * DialogManager_Ctor(undefined4 *param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int local_24;
  undefined4 *local_20;
  undefined4 *local_1c;
  
  local_20 = param_2;
  local_1c = param_1;
  Renderable_Ctor(param_1);
  S3dBase_Ctor((s3dBase *)(local_1c + 6));
  *local_1c = PTR_vtable_DialogManager_functions_000f40fc;
  local_1c[6] = PTR_vtable_DialogManager_functions_secondary_18_000f4100;
  Fixed_Zero(local_1c + 0xe);
  local_1c[0xf] = 0;
  local_1c[0x11] = 0;
  DialogResourcePointerVector_Ctor((DialogResourcePointerVector *)(local_1c + 0x13),0x20,10);
  S3dIO_Ctor((s3dIO *)(local_1c + 0x21));
  S3dLog_Ctor((s3dLog *)(local_1c + 0x24));
  puVar1 = local_1c;
  uVar3 = ScreenDescriptor_GetWidth(local_20);
  puVar2 = local_1c;
  puVar1[0xc] = uVar3;
  uVar3 = ScreenDescriptor_GetHeight((int)local_20);
  puVar2[0xd] = uVar3;
  local_24 = ScreenDescriptor_GetAspectRatio(local_20);
  Fixed_Copy(local_1c + 0xe,&local_24);
  local_1c[0x20] = 0;
  local_1c[0x1f] = 0;
  local_1c[0x1e] = 0;
  local_1c[0x1c] = 0;
  local_1c[0x1d] = 0;
  local_1c[0x19] = 0;
  local_1c[0x1a] = 0;
  local_1c[0x1b] = 0;
  local_1c[0x18] = 0;
  return local_1c;
}


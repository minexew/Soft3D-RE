// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000f6838
// Existing name: DialogManager_InternTextureName
// Exact native signature: int __stdcall DialogManager_InternTextureName(void * this, wchar16 * name)
// Body: 0x000f6838..0x000f69c3
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000fbc2c", "name": "Dialog_SetVisualResource"}, {"address": "000f5570", "name": "ParseStateSdtTable"}, {"address": "000f50a0", "name": "ParseStrSdtTable"}]
// callees: [{"address": "00098bd4", "name": "CopyWideString"}, {"address": "000f6f20", "name": "DialogResourcePointerVector_GetOrGrow"}, {"address": "000f7138", "name": "DialogResourcePointerVector_PushBack"}, {"address": "000f6ef8", "name": "DialogResourcePointerVector_Size"}, {"address": "000e4e78", "name": "ResManager_GetResource"}, {"address": "00098b7c", "name": "WideStringLength"}, {"address": "0013a09c", "name": "memset"}, {"address": "0013a18c", "name": "operator_delete"}, {"address": "0013a2d4", "name": "operator_new"}, {"address": "00098e2c", "name": "wcscmp"}]
// refs: ["0x00098b7c", "0x00098bd4", "0x00098e2c", "0x000e4e78", "0x000f6860", "0x000f68a8", "0x000f68c4", "0x000f6900", "0x000f6954", "0x000f697c", "0x000f69a8", "0x000f69c4", "0x000f69c8", "0x000f6ef8", "0x000f6f20", "0x000f7138", "0x0013a09c", "0x0013a18c", "0x0013a2d4", "0x00155b8c", "0x00155b9c", "0x0015db8c<0x000f69c4", "0x0015db9c<0x000f69c8"]


// InternTextureName scans existing names backward and returns the last duplicate. Only a missing
// name is appended and loaded as type-3 TextureRes at cache level 1. Real str.sdt has 136 unique
// initial names, reserved word 5, and three sounds.

int DialogManager_InternTextureName(void *this,wchar16 *name)

{
  int *piVar1;
  void **ppvVar2;
  uint uVar3;
  void *pvVar4;
  int32_t iVar5;
  int iVar6;
  int *local_28;
  int local_24;
  wchar16 *local_20;
  void *local_1c;
  
  local_20 = name;
  local_1c = this;
  local_24 = DialogResourcePointerVector_Size((DialogResourcePointerVector *)((int)this + 0x4c));
  while (iVar6 = local_24 + -1, local_24 != 0) {
    local_24 = iVar6;
    ppvVar2 = DialogResourcePointerVector_GetOrGrow
                        ((DialogResourcePointerVector *)((int)local_1c + 0x4c),iVar6);
    iVar6 = wcscmp((ushort *)((int)*ppvVar2 + 4),(ushort *)local_20);
    if (iVar6 == 0) {
      return local_24;
    }
  }
  local_24 = iVar6;
  uVar3 = WideStringLength(local_20);
  if (0x1e < uVar3) {
    return 0;
  }
  local_28 = operator_new(0x44);
  if (local_28 != (int *)0x0) {
    memset(local_28,0,0x44);
  }
  CopyWideString((wchar16 *)(local_28 + 1),local_20);
  piVar1 = local_28;
  if (*(int *)((int)local_1c + 0x40) == 2) {
    pvVar4 = ResManager_GetResource
                       (*(void **)((int)local_1c + 0x20),3,1,local_20,
                        (wchar16 *)PTR_u___uien__000f69c4);
    *piVar1 = (int)pvVar4;
  }
  else {
    pvVar4 = ResManager_GetResource
                       (*(void **)((int)local_1c + 0x20),3,1,local_20,
                        (wchar16 *)PTR_u___ui__000f69c8);
    *piVar1 = (int)pvVar4;
  }
  if (*local_28 == 0) {
    operator_delete(local_28);
    return 0;
  }
  iVar5 = DialogResourcePointerVector_PushBack
                    ((DialogResourcePointerVector *)((int)local_1c + 0x4c),&local_28);
  return iVar5;
}


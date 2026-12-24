// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e5cac
// Existing name: PointerVector_PushBackDuplicate2
// Exact native signature: int __stdcall PointerVector_PushBackDuplicate2(int * param_1, undefined4 * param_2)
// Body: 0x000e5cac..0x000e5d53
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000e5980", "name": "CollectCacheResourcePointers"}]
// callees: [{"address": "000e5d54", "name": "PointerVector_ReserveDuplicate3"}]
// refs: ["0x000e5d10", "0x000e5d54"]


// Resource-cache pointer-vector PushBack calls the independently matched reserve body at 0xe5d54;
// all other normalized instructions match PointerVector_PushBack.

int PointerVector_PushBackDuplicate2(int *param_1,undefined4 *param_2)

{
  int iVar1;
  
  iVar1 = *param_1;
  *param_1 = iVar1 + 1;
  if (param_1[1] < iVar1 + 1) {
    PointerVector_ReserveDuplicate3(param_1,param_1[1] + param_1[2],'\x01');
  }
  *(undefined4 *)(*param_1 * 4 + param_1[3] + -4) = *param_2;
  return *param_1 + -1;
}


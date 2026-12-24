// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e5868
// Existing name: PointerVector_CtorDuplicate3
// Exact native signature: undefined4 * __stdcall PointerVector_CtorDuplicate3(undefined4 * param_1, int param_2, int param_3)
// Body: 0x000e5868..0x000e5923
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000e5390", "name": "ResManager_ClearCache"}]
// callees: [{"address": "00139f4c", "name": "operator_new_array"}]
// refs: ["0x000e5898", "0x000e58ac", "0x000e5900", "0x000e5908", "0x00139f4c"]


// P16 duplicate audit: normalized ARM stream matches PointerVector_Ctor over 47 instructions after
// resolving PC literals and local branch targets. Raw addresses and literal-pool locations are not
// semantic differences. No additional portable API is implied.

undefined4 * PointerVector_CtorDuplicate3(undefined4 *param_1,int param_2,int param_3)

{
  void *local_24;
  int local_1c;
  int local_18;
  
  local_18 = param_2;
  if (param_2 < 0) {
    local_18 = 0;
  }
  local_1c = param_3;
  if (param_3 < 0) {
    local_1c = 0;
  }
  *param_1 = 0;
  param_1[1] = local_18;
  param_1[2] = local_1c;
  if ((int)param_1[1] < 1) {
    local_24 = (void *)0x0;
  }
  else {
    local_24 = operator_new_array(param_1[1] << 2);
  }
  param_1[3] = local_24;
  return param_1;
}


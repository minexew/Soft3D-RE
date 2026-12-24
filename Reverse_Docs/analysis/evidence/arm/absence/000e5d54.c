// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e5d54
// Existing name: PointerVector_ReserveDuplicate3
// Exact native signature: undefined __stdcall PointerVector_ReserveDuplicate3(int * param_1, int param_2, char param_3)
// Body: 0x000e5d54..0x000e5f0f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000e5a4c", "name": "PointerVector_AtDuplicate3"}, {"address": "000e5cac", "name": "PointerVector_PushBackDuplicate2"}]
// callees: [{"address": "0013a08c", "name": "operator_delete_array"}, {"address": "00139f4c", "name": "operator_new_array"}]
// refs: ["0x000e5d8c", "0x000e5dc4", "0x000e5dd0", "0x000e5dec", "0x000e5e2c", "0x000e5e34", "0x000e5e3c", "0x000e5e88", "0x000e5eac", "0x000e5eb8", "0x000e5ee4", "0x000e5ef0", "0x000e5f08", "0x00139f4c", "0x0013a08c"]


// P16 duplicate audit: normalized ARM stream matches PointerVector_Reserve over 111 instructions
// after resolving PC literals and local branch targets. Raw addresses and literal-pool locations
// are not semantic differences. No additional portable API is implied.

void PointerVector_ReserveDuplicate3(int *param_1,int param_2,char param_3)

{
  void *pvVar1;
  int local_28;
  int local_24;
  
  if (param_1[1] != param_2) {
    if (param_2 == 0) {
      if (param_1[3] != 0) {
        if (param_1[3] != 0) {
          operator_delete_array((void *)param_1[3]);
        }
        param_1[3] = 0;
      }
      *param_1 = 0;
      param_1[1] = 0;
    }
    else {
      pvVar1 = operator_new_array(param_2 << 2);
      if (param_3 == '\0') {
        *param_1 = 0;
      }
      else {
        if (param_1[1] < param_2) {
          local_24 = param_1[1];
        }
        else {
          local_24 = param_2;
        }
        for (local_28 = 0; local_28 < local_24; local_28 = local_28 + 1) {
          *(undefined4 *)(local_28 * 4 + (int)pvVar1) = *(undefined4 *)(local_28 * 4 + param_1[3]);
        }
        if (param_2 < *param_1) {
          *param_1 = param_2;
        }
      }
      if (param_1[3] != 0) {
        if (param_1[3] != 0) {
          operator_delete_array((void *)param_1[3]);
        }
        param_1[3] = 0;
      }
      param_1[3] = (int)pvVar1;
      param_1[1] = param_2;
    }
  }
  return;
}


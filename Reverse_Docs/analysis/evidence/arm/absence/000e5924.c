// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e5924
// Existing name: PointerVector_DtorDuplicate3
// Exact native signature: int __stdcall PointerVector_DtorDuplicate3(int param_1)
// Body: 0x000e5924..0x000e597f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000e5390", "name": "ResManager_ClearCache"}]
// callees: [{"address": "0013a08c", "name": "operator_delete_array"}]
// refs: ["0x000e5964", "0x000e5970", "0x0013a08c"]


// P16 duplicate audit: normalized ARM stream matches PointerVector_Dtor over 23 instructions after
// resolving PC literals and local branch targets. Raw addresses and literal-pool locations are not
// semantic differences. No additional portable API is implied.

int PointerVector_DtorDuplicate3(int param_1)

{
  if (*(int *)(param_1 + 0xc) != 0) {
    if (*(int *)(param_1 + 0xc) != 0) {
      operator_delete_array(*(void **)(param_1 + 0xc));
    }
    *(undefined4 *)(param_1 + 0xc) = 0;
  }
  return param_1;
}


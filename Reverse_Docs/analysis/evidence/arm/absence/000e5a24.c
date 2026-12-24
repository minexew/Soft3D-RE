// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e5a24
// Existing name: PointerVector_SizeDuplicate2
// Exact native signature: undefined4 __stdcall PointerVector_SizeDuplicate2(undefined4 * param_1)
// Body: 0x000e5a24..0x000e5a4b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000e5390", "name": "ResManager_ClearCache"}]
// callees: []
// refs: []


// P16 duplicate audit: normalized ARM stream matches PointerVector_Size over 10 instructions after
// resolving PC literals and local branch targets. Raw addresses and literal-pool locations are not
// semantic differences. No additional portable API is implied.

undefined4 PointerVector_SizeDuplicate2(undefined4 *param_1)

{
  return *param_1;
}


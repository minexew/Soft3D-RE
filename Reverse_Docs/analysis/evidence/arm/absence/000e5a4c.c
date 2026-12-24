// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e5a4c
// Existing name: PointerVector_AtDuplicate3
// Exact native signature: int __stdcall PointerVector_AtDuplicate3(int * param_1, int param_2)
// Body: 0x000e5a4c..0x000e5b17
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000e5390", "name": "ResManager_ClearCache"}]
// callees: [{"address": "000e5d54", "name": "PointerVector_ReserveDuplicate3"}]
// refs: ["0x000e5ad8", "0x000e5af8", "0x000e5d54"]


// Resource-cache pointer-vector GetOrGrow calls the independently matched reserve body at 0xe5d54;
// all other normalized instructions match PointerVector_At.

int PointerVector_AtDuplicate3(int *param_1,int param_2)

{
  int local_1c;
  
  if ((*param_1 <= param_2) && (*param_1 = param_2 + 1, param_1[1] < *param_1)) {
    local_1c = *param_1 - param_1[1];
    if (local_1c < param_1[2]) {
      local_1c = param_1[2];
    }
    PointerVector_ReserveDuplicate3(param_1,param_1[1] + local_1c,'\x01');
  }
  return param_2 * 4 + param_1[3];
}


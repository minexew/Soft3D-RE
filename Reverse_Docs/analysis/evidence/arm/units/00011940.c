// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00011940
// Existing name: VisUnit_PostUpdate
// Exact native signature: void __stdcall VisUnit_PostUpdate(undefined this)
// Body: 0x00011940..0x000119ab
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0008ed24", "name": "BullyDay3_PostUpdate"}, {"address": "000246c8", "name": "BullyDay5_PostUpdate"}, {"address": "00021aa8", "name": "DarkKen_PostUpdate"}, {"address": "00092ce8", "name": "FatMaid_PostUpdate"}, {"address": "0001d8f4", "name": "Lord_PostUpdate"}, {"address": "0003b728", "name": "Player_PostUpdate"}, {"address": "00032934", "name": "Things_PostUpdate"}]
// callees: [{"address": "000eaccc", "name": "Object_AdvanceAnimation"}]
// refs: ["0x000119a4", "0x000eaccc"]


// Advances primary and optional shadow-object animation and records completion.

void VisUnit_PostUpdate(int param_1)

{
  int iVar1;
  
  if (*(int *)(param_1 + 0x68) != 0) {
    iVar1 = Object_AdvanceAnimation(*(Object **)(param_1 + 0x58));
    *(int *)(param_1 + 0x6c) = iVar1;
    if ((*(char *)(param_1 + 0x5c) != '\0') && (*(int *)(param_1 + 0x60) != 0)) {
      Object_AdvanceAnimation(*(Object **)(param_1 + 0x60));
    }
  }
  return;
}


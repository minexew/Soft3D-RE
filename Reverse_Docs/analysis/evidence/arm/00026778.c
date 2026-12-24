// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00026778
// Existing name: Resource_GetName
// Exact native signature: int __stdcall Resource_GetName(int param_1)
// Body: 0x00026778..0x0002679f
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000828a0", "name": "Breakable_SaveState"}, {"address": "0003fa1c", "name": "Pickable_SaveState"}, {"address": "00032544", "name": "Pushable_SaveState"}, {"address": "0002ff34", "name": "Scene_SaveSave"}, {"address": "0003261c", "name": "Things_SaveState"}, {"address": "000263b8", "name": "VisUnit_SaveState"}]
// callees: []
// refs: []


int Resource_GetName(int param_1)

{
  return param_1 + 0xa8;
}


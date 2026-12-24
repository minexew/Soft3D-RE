// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00026750
// Existing name: Resource_GetDirectory
// Exact native signature: int __stdcall Resource_GetDirectory(int param_1)
// Body: 0x00026750..0x00026777
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0003261c", "name": "Things_SaveState"}, {"address": "000263b8", "name": "VisUnit_SaveState"}]
// callees: []
// refs: []


int Resource_GetDirectory(int param_1)

{
  return param_1 + 0xe8;
}


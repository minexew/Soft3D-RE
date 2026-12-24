// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x001240e8
// Existing name: FixedTanDuplicate
// Exact native signature: int __stdcall FixedTanDuplicate(short angle)
// Body: 0x001240e8..0x00124117
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00122674", "name": "Matrix4_SetPerspectiveTanNegativeDepth"}, {"address": "001223ac", "name": "Matrix4_SetPerspectiveTanPositiveDepth"}]
// callees: [{"address": "00124fb0", "name": "FixedTan"}]
// refs: ["0x00124fb0"]


int FixedTanDuplicate(short angle)

{
  int iVar1;
  
  iVar1 = FixedTan(angle);
  return iVar1;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00061af4
// Existing name: FixedCosLookup
// Exact native signature: int __stdcall FixedCosLookup(short param_1)
// Body: 0x00061af4..0x00061b37
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00079e38", "name": "CameraController_ConfigureOrbit"}, {"address": "0007a1ac", "name": "CameraController_Update"}, {"address": "00061ac4", "name": "FixedCos"}]
// callees: [{"address": "00124e78", "name": "FixedSinLookup"}]
// refs: ["0x00124e78"]


int FixedCosLookup(short param_1)

{
  int iVar1;
  
  iVar1 = FixedSinLookup(param_1 + 0x800U & 0x1fff);
  return iVar1;
}


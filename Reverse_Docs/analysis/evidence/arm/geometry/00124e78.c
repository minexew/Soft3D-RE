// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00124e78
// Existing name: FixedSinLookup
// Exact native signature: int __stdcall FixedSinLookup(ushort angle)
// Body: 0x00124e78..0x00124fab
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00079e38", "name": "CameraController_ConfigureOrbit"}, {"address": "0007a1ac", "name": "CameraController_Update"}, {"address": "00061af4", "name": "FixedCosLookup"}, {"address": "00061b38", "name": "FixedSin"}]
// callees: [{"address": "000116c8", "name": "FixedNegate"}, {"address": "00010d98", "name": "Fixed_Set"}]
// refs: ["0x00000000<0x001a0080", "0x00010d98", "0x000116c8", "0x00124ef8", "0x00124f28", "0x00124f78", "0x00124fa0", "0x00124fac", "0x001a0080<0x00124fac"]


// Quarter-wave sine lookup using g_lFixedSinTable at 0x001a0080. Angle bit 0x800 mirrors the low
// 11-bit index; bit 0x1000 negates with 32-bit wrapping. Other high bits are ignored.

int FixedSinLookup(ushort angle)

{
  int local_30;
  int local_2c;
  int aiStack_28 [2];
  int local_20;
  int aiStack_1c [2];
  ushort local_12;
  
  local_12 = angle;
  if ((angle >> 0xb & 1) == 0) {
    if ((angle >> 0xc & 1) == 0) {
      Fixed_Set(&local_2c,*(undefined4 *)(PTR_g_lFixedSinTable_00124fac + (angle & 0x7ff) * 4));
      local_30 = local_2c;
    }
    else {
      Fixed_Set(aiStack_28,*(undefined4 *)(PTR_g_lFixedSinTable_00124fac + (angle & 0x7ff) * 4));
      local_30 = FixedNegate(aiStack_28);
    }
  }
  else if ((angle >> 0xc & 1) == 0) {
    Fixed_Set(&local_20,
              *(undefined4 *)(PTR_g_lFixedSinTable_00124fac + (0x800 - (angle & 0x7ff)) * 4));
    local_30 = local_20;
  }
  else {
    Fixed_Set(aiStack_1c,
              *(undefined4 *)(PTR_g_lFixedSinTable_00124fac + (0x800 - (angle & 0x7ff)) * 4));
    local_30 = FixedNegate(aiStack_1c);
  }
  return local_30;
}


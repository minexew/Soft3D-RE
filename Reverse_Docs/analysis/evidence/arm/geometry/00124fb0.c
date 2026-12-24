// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00124fb0
// Existing name: FixedTan
// Exact native signature: int __stdcall FixedTan(short angle)
// Body: 0x00124fb0..0x0012504b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000fc8c0", "name": "Camera_Ctor"}, {"address": "000fc238", "name": "Camera_CtorDuplicate"}, {"address": "000fd138", "name": "Camera_SetProjection"}, {"address": "001240e8", "name": "FixedTanDuplicate"}]
// callees: [{"address": "000116c8", "name": "FixedNegate"}, {"address": "00010d98", "name": "Fixed_Set"}]
// refs: ["0x00000000<0x001a2084", "0x00010d98", "0x000116c8", "0x00125018", "0x00125040", "0x0012504c", "0x0019a084", "0x001a2084<0x0012504c"]


// Quarter-wave tangent lookup using g_lFixedTanTable at 0x001a2084. Angle bit 0x800 mirrors and
// negates; bit 0x1000 is ignored. Angle 0x800 returns 0x80000001.

int FixedTan(short angle)

{
  int local_24;
  int local_20;
  int aiStack_1c [2];
  short local_12;
  
  local_12 = angle;
  if (((ushort)angle >> 0xb & 1) == 0) {
    Fixed_Set(&local_20,*(undefined4 *)(PTR_g_lFixedTanTable_0012504c + ((ushort)angle & 0x7ff) * 4)
             );
    local_24 = local_20;
  }
  else {
    Fixed_Set(aiStack_1c,
              *(undefined4 *)(PTR_g_lFixedTanTable_0012504c + (0x800 - ((ushort)angle & 0x7ff)) * 4)
             );
    local_24 = FixedNegate(aiStack_1c);
  }
  return local_24;
}


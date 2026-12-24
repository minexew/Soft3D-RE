// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00124214
// Existing name: Fixed_ReadReciprocalTable
// Exact native signature: undefined4 __stdcall Fixed_ReadReciprocalTable(ushort param_1)
// Body: 0x00124214..0x0012423f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 230, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:230", "unsaved_changes": false}
// labels: []
// callers: [{"address": "001166b4", "name": "Animation_SampleMorph"}, {"address": "00115f30", "name": "Animation_SampleTransform"}, {"address": "00109e78", "name": "Bsp_ReciprocalMagnitude"}, {"address": "001069f8", "name": "Fixed_ReciprocalUnsigned16"}, {"address": "00106b90", "name": "Fixed_ReciprocalUnsigned17"}]
// callees: []
// refs: ["0x00124240", "0x00158080", "0x00160080<0x00124240"]


undefined4 Fixed_ReadReciprocalTable(ushort param_1)

{
  return *(undefined4 *)(PTR_g_lFixedReciprocalTable_00124240 + (uint)param_1 * 4);
}


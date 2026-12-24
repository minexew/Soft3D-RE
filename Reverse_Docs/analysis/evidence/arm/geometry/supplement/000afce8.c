// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000afce8
// Existing name: Fixed_ReciprocalQuarter
// Exact native signature: int __stdcall Fixed_ReciprocalQuarter(int * value)
// Body: 0x000afce8..0x000afd37
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 230, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:230", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000af658", "name": "FogShader_BuildAttenuationTable"}, {"address": "000ed5bc", "name": "ObjectMaterial_SetIntensityBounce"}]
// callees: [{"address": "00010d98", "name": "Fixed_Set"}, {"address": "00139ffc", "name": "__aeabi_idivmod"}]
// refs: ["0x00010d98", "0x00139ffc"]


// Reciprocal quarter helper: signed 0x40000000 / (value >> 2). A zero shifted denominator reaches
// imported __aeabi_idivmod; portable deliberately returns zero there pending target-runtime
// evidence.

int Fixed_ReciprocalQuarter(int *value)

{
  int local_1c;
  undefined4 local_18;
  int *local_14;
  
  local_14 = value;
  local_18 = __aeabi_idivmod(0x40000000,*value >> 2);
  Fixed_Set(&local_1c,local_18);
  return local_1c;
}


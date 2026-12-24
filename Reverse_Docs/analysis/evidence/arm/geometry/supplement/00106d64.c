// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00106d64
// Existing name: Fixed_ReciprocalSigned17
// Exact native signature: int __stdcall Fixed_ReciprocalSigned17(int value)
// Body: 0x00106d64..0x00106db3
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 230, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:230", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00105940", "name": "Bsp_SampleLightFace"}, {"address": "00105f5c", "name": "Bsp_TraverseLightmapSplat"}]
// callees: [{"address": "00106b90", "name": "Fixed_ReciprocalUnsigned17"}]
// refs: ["0x00106b90", "0x00106d94", "0x00106da8"]


// Signed reciprocal-17 wrapper: values <=0 negate input and result with 32-bit wrapping, so zero
// returns 2.

int Fixed_ReciprocalSigned17(int value)

{
  int local_18;
  
  if (value < 1) {
    local_18 = Fixed_ReciprocalUnsigned17(-value);
    local_18 = -local_18;
  }
  else {
    local_18 = Fixed_ReciprocalUnsigned17(value);
  }
  return local_18;
}


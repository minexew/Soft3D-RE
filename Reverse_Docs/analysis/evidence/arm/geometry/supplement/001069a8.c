// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x001069a8
// Existing name: Fixed_ReciprocalSigned16
// Exact native signature: int __stdcall Fixed_ReciprocalSigned16(int value)
// Body: 0x001069a8..0x001069f7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 230, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:230", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000ff964", "name": "Bsp_RenderFace"}]
// callees: [{"address": "001069f8", "name": "Fixed_ReciprocalUnsigned16"}]
// refs: ["0x001069d8", "0x001069ec", "0x001069f8"]


// Signed reciprocal-16 wrapper: values <=0 negate both input and result with 32-bit wrapping, so
// zero returns 4 and INT32_MIN follows the wrapped magnitude path.

int Fixed_ReciprocalSigned16(int value)

{
  int local_18;
  
  if (value < 1) {
    local_18 = Fixed_ReciprocalUnsigned16(-value);
    local_18 = -local_18;
  }
  else {
    local_18 = Fixed_ReciprocalUnsigned16(value);
  }
  return local_18;
}


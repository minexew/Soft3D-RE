// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x001069f8
// Existing name: Fixed_ReciprocalUnsigned16
// Exact native signature: int __stdcall Fixed_ReciprocalUnsigned16(uint value)
// Body: 0x001069f8..0x00106b8f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 230, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:230", "unsaved_changes": false}
// labels: []
// callers: [{"address": "001069a8", "name": "Fixed_ReciprocalSigned16"}]
// callees: [{"address": "00124214", "name": "Fixed_ReadReciprocalTable"}]
// refs: ["0x00106a44", "0x00106a7c", "0x00106ab8", "0x00106af4", "0x00106b2c", "0x00106b60", "0x00106b84", "0x00124214"]


// Unsigned reciprocal ladder using the 65536-entry table at 0x00160080. Thresholds are
// 0x10000,0x40000,0x100000,0x400000,0x1000000,0x4000000; table indices truncate to 16 bits and
// post-shifts are arithmetic.

int Fixed_ReciprocalUnsigned16(uint value)

{
  int local_18;
  
  if (value < 0x10000) {
    local_18 = Fixed_ReadReciprocalTable((ushort)value);
    local_18 = local_18 << 2;
  }
  else if (value < 0x40000) {
    local_18 = Fixed_ReadReciprocalTable((ushort)(value >> 2));
  }
  else if (value < 0x100000) {
    local_18 = Fixed_ReadReciprocalTable((ushort)(value >> 4));
    local_18 = local_18 >> 2;
  }
  else if (value < 0x400000) {
    local_18 = Fixed_ReadReciprocalTable((ushort)(value >> 6));
    local_18 = local_18 >> 4;
  }
  else if (value < 0x1000000) {
    local_18 = Fixed_ReadReciprocalTable((ushort)(value >> 8));
    local_18 = local_18 >> 6;
  }
  else if (value < 0x4000000) {
    local_18 = Fixed_ReadReciprocalTable((ushort)(value >> 10));
    local_18 = local_18 >> 8;
  }
  else {
    local_18 = Fixed_ReadReciprocalTable((ushort)(value >> 0xc));
    local_18 = local_18 >> 10;
  }
  return local_18;
}


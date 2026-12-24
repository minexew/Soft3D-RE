// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00106b90
// Existing name: Fixed_ReciprocalUnsigned17
// Exact native signature: int __stdcall Fixed_ReciprocalUnsigned17(uint value)
// Body: 0x00106b90..0x00106cc3
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 230, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:230", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00100f60", "name": "Bsp_ProjectPolygon"}, {"address": "00106d64", "name": "Fixed_ReciprocalSigned17"}]
// callees: [{"address": "00124214", "name": "Fixed_ReadReciprocalTable"}]
// refs: ["0x00106be0", "0x00106c1c", "0x00106c58", "0x00106c94", "0x00106cb8", "0x00124214"]


// Unsigned reciprocal-17 ladder using the same native table. Thresholds are
// 0x20000,0x80000,0x200000,0x800000; index shifts 1,3,5,7,9 and result shifts 1,-1,-3,-5,-7.

int Fixed_ReciprocalUnsigned17(uint value)

{
  int local_18;
  
  if (value < 0x20000) {
    local_18 = Fixed_ReadReciprocalTable((ushort)(value >> 1));
    local_18 = local_18 << 1;
  }
  else if (value < 0x80000) {
    local_18 = Fixed_ReadReciprocalTable((ushort)(value >> 3));
    local_18 = local_18 >> 1;
  }
  else if (value < 0x200000) {
    local_18 = Fixed_ReadReciprocalTable((ushort)(value >> 5));
    local_18 = local_18 >> 3;
  }
  else if (value < 0x800000) {
    local_18 = Fixed_ReadReciprocalTable((ushort)(value >> 7));
    local_18 = local_18 >> 5;
  }
  else {
    local_18 = Fixed_ReadReciprocalTable((ushort)(value >> 9));
    local_18 = local_18 >> 7;
  }
  return local_18;
}


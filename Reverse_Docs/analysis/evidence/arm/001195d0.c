// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x001195d0
// Existing name: OutputStream_WriteBoundsBE
// Exact native signature: int __stdcall OutputStream_WriteBoundsBE(OutputStream * this, ObjectBounds * value)
// Body: 0x001195d0..0x00119653
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000267a0", "name": "GameUnit_SaveState"}]
// callees: [{"address": "00119400", "name": "OutputStream_WriteVec3BE"}]
// refs: ["0x00119400", "0x00119610", "0x00119640"]


// Write minimum and maximum vectors as six big-endian fixed-point words.

int OutputStream_WriteBoundsBE(OutputStream *this,ObjectBounds *value)

{
  int local_20;
  
  local_20 = OutputStream_WriteVec3BE(this,&value->minimum);
  if ((local_20 == 0) && (local_20 = OutputStream_WriteVec3BE(this,&value->maximum), local_20 == 0))
  {
    local_20 = 0;
  }
  return local_20;
}


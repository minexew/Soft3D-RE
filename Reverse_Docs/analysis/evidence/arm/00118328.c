// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00118328
// Existing name: InputStream_ReadBoundsBE
// Exact native signature: int __stdcall InputStream_ReadBoundsBE(InputStream * this, ObjectBounds * value)
// Body: 0x00118328..0x001183ab
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00026334", "name": "GameUnit_LoadState"}]
// callees: [{"address": "00118190", "name": "InputStream_ReadVec3BE"}]
// refs: ["0x00118190", "0x00118368", "0x00118398"]


// Read minimum and maximum vectors as six big-endian fixed-point words.

int InputStream_ReadBoundsBE(InputStream *this,ObjectBounds *value)

{
  int local_20;
  
  local_20 = InputStream_ReadVec3BE(this,&value->minimum);
  if ((local_20 == 0) && (local_20 = InputStream_ReadVec3BE(this,&value->maximum), local_20 == 0)) {
    local_20 = 0;
  }
  return local_20;
}


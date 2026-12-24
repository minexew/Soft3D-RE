// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0011936c
// Existing name: OutputStream_WriteVec2BE
// Exact native signature: int __stdcall OutputStream_WriteVec2BE(OutputStream * this, Vec2 * value)
// Body: 0x0011936c..0x001193ff
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "001191e8", "name": "OutputStream_WriteFixedBE"}]
// refs: ["0x001191e8", "0x001193b4", "0x001193ec"]


// Write two big-endian fixed-point components and stop on the first error.

int OutputStream_WriteVec2BE(OutputStream *this,Vec2 *value)

{
  int local_20;
  
  local_20 = OutputStream_WriteFixedBE(this,value->nX);
  if ((local_20 == 0) && (local_20 = OutputStream_WriteFixedBE(this,value->nY), local_20 == 0)) {
    local_20 = 0;
  }
  return local_20;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x001194cc
// Existing name: OutputStream_WriteVec4BE
// Exact native signature: int __stdcall OutputStream_WriteVec4BE(OutputStream * this, Vec4 * value)
// Body: 0x001194cc..0x001195cf
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "001191e8", "name": "OutputStream_WriteFixedBE"}]
// refs: ["0x001191e8", "0x00119514", "0x0011954c", "0x00119584", "0x001195bc"]


// Write four big-endian fixed-point components and stop on the first error.

int OutputStream_WriteVec4BE(OutputStream *this,Vec4 *value)

{
  int local_20;
  
  local_20 = OutputStream_WriteFixedBE(this,value->nX);
  if ((((local_20 == 0) && (local_20 = OutputStream_WriteFixedBE(this,value->nY), local_20 == 0)) &&
      (local_20 = OutputStream_WriteFixedBE(this,value->nZ), local_20 == 0)) &&
     (local_20 = OutputStream_WriteFixedBE(this,value->nW), local_20 == 0)) {
    local_20 = 0;
  }
  return local_20;
}


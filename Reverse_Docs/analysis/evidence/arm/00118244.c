// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00118244
// Existing name: InputStream_ReadVec4BE
// Exact native signature: int __stdcall InputStream_ReadVec4BE(InputStream * this, Vec4 * value)
// Body: 0x00118244..0x00118327
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "0011800c", "name": "InputStream_ReadFixedBE"}]
// refs: ["0x0011800c", "0x00118284", "0x001182b4", "0x001182e4", "0x00118314"]


// Read four big-endian fixed-point components and stop on the first error.

int InputStream_ReadVec4BE(InputStream *this,Vec4 *value)

{
  int local_20;
  
  local_20 = InputStream_ReadFixedBE(this,&value->nX);
  if ((((local_20 == 0) && (local_20 = InputStream_ReadFixedBE(this,&value->nY), local_20 == 0)) &&
      (local_20 = InputStream_ReadFixedBE(this,&value->nZ), local_20 == 0)) &&
     (local_20 = InputStream_ReadFixedBE(this,&value->nW), local_20 == 0)) {
    local_20 = 0;
  }
  return local_20;
}


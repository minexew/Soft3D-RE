// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00118c18
// Existing name: OutputStream_Assign
// Exact native signature: OutputStream * __stdcall OutputStream_Assign(OutputStream * this, OutputStream * other)
// Body: 0x00118c18..0x00118c5f
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "00118be4", "name": "OutputStream_Clear"}, {"address": "00118a2c", "name": "OutputStream_Write"}]
// refs: ["0x00118a2c", "0x00118be4"]


// Clear, then append the other stream stored size, including its sentinel byte.

OutputStream * OutputStream_Assign(OutputStream *this,OutputStream *other)

{
  OutputStream_Clear(this);
  OutputStream_Write(this,other->pBuffer,other->nSize);
  return this;
}


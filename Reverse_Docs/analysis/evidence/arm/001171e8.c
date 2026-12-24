// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x001171e8
// Existing name: Stream_CtorDefault
// Exact native signature: Stream * __stdcall Stream_CtorDefault(Stream * this)
// Body: 0x001171e8..0x0011723b
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00117984", "name": "InputStream_CtorDefault"}, {"address": "0011885c", "name": "OutputStream_CtorDefault"}]
// callees: []
// refs: ["0x0011723c", "0x00117624<0x0015fef8", "0x00157ef8", "0x0015fef8<0x0011723c"]


// Initialize an empty owned buffer, zero logical size, and zero cursor.

Stream * Stream_CtorDefault(Stream *this)

{
  this->pVtable = PTR_vtable_Stream_functions_0011723c;
  this->pBuffer = (void *)0x0;
  this->nSize = 0;
  this->nPosition = 0;
  return this;
}


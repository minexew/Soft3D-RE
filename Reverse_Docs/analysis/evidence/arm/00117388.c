// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00117388
// Existing name: Stream_CtorCopy
// Exact native signature: Stream * __stdcall Stream_CtorCopy(Stream * this, Stream * other)
// Body: 0x00117388..0x0011741b
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00119dc0", "name": "OutputStream_CtorCopy"}]
// callees: [{"address": "000a7578", "name": "AllocateMemory"}, {"address": "000a7670", "name": "CopyMemory"}]
// refs: ["0x000a7578", "0x000a7670", "0x0011740c", "0x0011741c", "0x00117624<0x0015fef8", "0x00157ef8", "0x0015fef8<0x0011741c"]


// Deep-copy size, cursor, and owned bytes from another stream.

Stream * Stream_CtorCopy(Stream *this,Stream *other)

{
  void *pvVar1;
  
  this->pVtable = PTR_vtable_Stream_functions_0011741c;
  this->nSize = other->nSize;
  this->nPosition = other->nPosition;
  if (0 < this->nSize) {
    pvVar1 = AllocateMemory(this->nSize);
    this->pBuffer = pvVar1;
    CopyMemory(this->pBuffer,other->pBuffer,this->nSize);
  }
  return this;
}


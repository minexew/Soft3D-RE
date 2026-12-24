// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x001174b8
// Existing name: Stream_CtorFromMemory
// Exact native signature: Stream * __stdcall Stream_CtorFromMemory(Stream * this, void * data, int size)
// Body: 0x001174b8..0x0011752f
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "001178ec", "name": "InputStream_CtorFromMemory"}]
// callees: [{"address": "000a7578", "name": "AllocateMemory"}, {"address": "000a7670", "name": "CopyMemory"}]
// refs: ["0x000a7578", "0x000a7670", "0x00117520", "0x00117530", "0x00117624<0x0015fef8", "0x00157ef8", "0x0015fef8<0x00117530"]


// Deep-copy size bytes. Raw constructor size is the sentinel-inclusive stored size, so the final
// byte is not readable.

Stream * Stream_CtorFromMemory(Stream *this,void *data,int size)

{
  void *pvVar1;
  
  this->pVtable = PTR_vtable_Stream_functions_00117530;
  this->nSize = size;
  if (0 < this->nSize) {
    pvVar1 = AllocateMemory(size);
    this->pBuffer = pvVar1;
    CopyMemory(this->pBuffer,data,size);
  }
  return this;
}


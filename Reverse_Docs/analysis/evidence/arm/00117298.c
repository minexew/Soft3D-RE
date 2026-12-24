// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00117298
// Existing name: Stream_CtorSize
// Exact native signature: Stream * __stdcall Stream_CtorSize(Stream * this, int size)
// Body: 0x00117298..0x0011730b
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000a7578", "name": "AllocateMemory"}, {"address": "000a76dc", "name": "FillMemory"}]
// refs: ["0x000a7578", "0x000a76dc", "0x001172fc", "0x0011730c", "0x00117624<0x0015fef8", "0x00157ef8", "0x0015fef8<0x0011730c"]


// Allocate size bytes and clear the first four bytes. The cursor remains zero.

Stream * Stream_CtorSize(Stream *this,int size)

{
  void *pvVar1;
  
  this->pVtable = PTR_vtable_Stream_functions_0011730c;
  this->nSize = size;
  if (0 < this->nSize) {
    pvVar1 = AllocateMemory(size);
    this->pBuffer = pvVar1;
    FillMemory(this->pBuffer,0,4);
  }
  return this;
}


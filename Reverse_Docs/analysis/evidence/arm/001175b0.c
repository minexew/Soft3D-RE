// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x001175b0
// Existing name: Stream_DtorHelper
// Exact native signature: Stream * __stdcall Stream_DtorHelper(Stream * this)
// Body: 0x001175b0..0x0011761f
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0000f5c0", "name": "InputStream_DeletingDtor"}, {"address": "0000f660", "name": "InputStream_Dtor"}, {"address": "0000ed20", "name": "InputStream_DtorDuplicate"}, {"address": "0000f7a0", "name": "OutputStream_DeletingDtor"}, {"address": "0000f7f8", "name": "OutputStream_Dtor"}, {"address": "0000ee14", "name": "OutputStream_DtorDuplicate"}]
// callees: [{"address": "000a764c", "name": "FreeMemory"}, {"address": "0013a18c", "name": "operator_delete"}]
// refs: ["0x000a764c", "0x001175f8", "0x00117620", "0x00117624<0x0015fef8", "0x00157ef8", "0x0015fef8<0x00117620"]


// WARNING: Removing unreachable block (ram,0x00117608)
// Release the owned buffer during base and derived destruction.

Stream * Stream_DtorHelper(Stream *this)

{
  this->pVtable = PTR_vtable_Stream_functions_00117620;
  if (this->pBuffer != (void *)0x0) {
    FreeMemory(this->pBuffer);
    this->pBuffer = (void *)0x0;
  }
  return this;
}


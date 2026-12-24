// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00117b34
// Existing name: InputDataStream_CtorFromMemory
// Exact native signature: InputDataStream * __stdcall InputDataStream_CtorFromMemory(InputDataStream * this, void * data, int size)
// Body: 0x00117b34..0x00117b7b
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0011851c", "name": "InputFileStream_Ctor"}, {"address": "001183ac", "name": "InputFileStream_CtorDuplicate"}]
// callees: [{"address": "001178ec", "name": "InputStream_CtorFromMemory"}]
// refs: ["0x0000ec80<0x0013af08", "0x001178ec", "0x00117b7c", "0x0013af08<0x00117b7c"]


// Construct a data input stream from sentinel-sized owned memory.

InputDataStream * InputDataStream_CtorFromMemory(InputDataStream *this,void *data,int size)

{
  InputStream_CtorFromMemory((InputStream *)this,data,size);
  this->pVtable = PTR_vtable_InputDataStream_functions_00117b7c;
  return this;
}


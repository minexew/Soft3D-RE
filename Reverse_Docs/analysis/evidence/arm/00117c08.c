// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00117c08
// Existing name: InputDataStream_CtorDefault
// Exact native signature: InputDataStream * __stdcall InputDataStream_CtorDefault(InputDataStream * this)
// Body: 0x00117c08..0x00117c3f
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0000d860", "name": "MyClientSession_Ctor"}, {"address": "0000d5f8", "name": "MyClientSession_CtorDuplicate"}]
// callees: [{"address": "00117984", "name": "InputStream_CtorDefault"}]
// refs: ["0x0000ec80<0x0013af08", "0x00117984", "0x00117c40", "0x0013af08<0x00117c40"]


// Construct an empty data input stream.

InputDataStream * InputDataStream_CtorDefault(InputDataStream *this)

{
  InputStream_CtorDefault((InputStream *)this);
  this->pVtable = PTR_vtable_InputDataStream_functions_00117c40;
  return this;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0000edbc
// Existing name: OutputDataStream_Dtor
// Exact native signature: OutputDataStream * __stdcall OutputDataStream_Dtor(OutputDataStream * this)
// Body: 0x0000edbc..0x0000ee0f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0000dbb0", "name": "MyClientSession_DtorDuplicate"}]
// callees: [{"address": "0000ee14", "name": "OutputStream_DtorDuplicate"}, {"address": "0013a18c", "name": "operator_delete"}]
// refs: ["0x0000edbc<0x0013aee8", "0x0000ee10", "0x0000ee14", "0x0013aee8<0x0000ee10"]


// WARNING: Removing unreachable block (ram,0x0000edf8)
// OutputDataStream vtable destructor slot 0; destroy the base output stream.

OutputDataStream * OutputDataStream_Dtor(OutputDataStream *this)

{
  this->pVtable = PTR_vtable_OutputDataStream_functions_0000ee10;
  OutputStream_DtorDuplicate((Stream *)this);
  return this;
}


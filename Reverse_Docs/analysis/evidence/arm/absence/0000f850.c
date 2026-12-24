// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0000f850
// Existing name: OutputDataStream_DeletingDtor
// Exact native signature: OutputDataStream * __stdcall OutputDataStream_DeletingDtor(OutputDataStream * this)
// Body: 0x0000f850..0x0000f8a3
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "0000ee14", "name": "OutputStream_DtorDuplicate"}, {"address": "0013a18c", "name": "operator_delete"}]
// refs: ["0x0000edbc<0x0013aee8", "0x0000ee14", "0x0000f8a4", "0x0013a18c", "0x0013aee8<0x0000f8a4"]


// OutputDataStream deleting destructor; destroy the base and delete this.

OutputDataStream * OutputDataStream_DeletingDtor(OutputDataStream *this)

{
  this->pVtable = PTR_vtable_OutputDataStream_functions_0000f8a4;
  OutputStream_DtorDuplicate((Stream *)this);
  operator_delete(this);
  return this;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00119e68
// Existing name: OutputDataStream_CtorDefault
// Exact native signature: OutputDataStream * __stdcall OutputDataStream_CtorDefault(OutputDataStream * this)
// Body: 0x00119e68..0x00119e9f
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "001197c8", "name": "OutputFileStream_Ctor"}, {"address": "00119654", "name": "OutputFileStream_CtorDuplicate"}]
// callees: [{"address": "0011885c", "name": "OutputStream_CtorDefault"}]
// refs: ["0x0000edbc<0x0013aee8", "0x0011885c", "0x00119ea0", "0x0013aee8<0x00119ea0"]


// Construct an empty data output stream.

OutputDataStream * OutputDataStream_CtorDefault(OutputDataStream *this)

{
  OutputStream_CtorDefault((OutputStream *)this);
  this->pVtable = PTR_vtable_OutputDataStream_functions_00119ea0;
  return this;
}


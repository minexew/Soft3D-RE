// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0011885c
// Existing name: OutputStream_CtorDefault
// Exact native signature: OutputStream * __stdcall OutputStream_CtorDefault(OutputStream * this)
// Body: 0x0011885c..0x0011889f
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00119e68", "name": "OutputDataStream_CtorDefault"}, {"address": "0000ee68", "name": "OutputDataStream_CtorEmbedded"}]
// callees: [{"address": "001171e8", "name": "Stream_CtorDefault"}]
// refs: ["0x0000f7f8<0x0013aef8", "0x001171e8", "0x001188a0", "0x0013aef8<0x001188a0"]


// Construct an empty output stream with zero capacity.

OutputStream * OutputStream_CtorDefault(OutputStream *this)

{
  Stream_CtorDefault((Stream *)this);
  this->pVtable = PTR_vtable_OutputStream_functions_001188a0;
  this->nCapacity = 0;
  return this;
}


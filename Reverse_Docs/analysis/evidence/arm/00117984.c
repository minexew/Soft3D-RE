// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00117984
// Existing name: InputStream_CtorDefault
// Exact native signature: InputStream * __stdcall InputStream_CtorDefault(InputStream * this)
// Body: 0x00117984..0x001179bb
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00117c08", "name": "InputDataStream_CtorDefault"}]
// callees: [{"address": "001171e8", "name": "Stream_CtorDefault"}]
// refs: ["0x0000f660<0x0013af18", "0x001171e8", "0x001179bc", "0x0013af18<0x001179bc"]


// Construct an empty input stream.

InputStream * InputStream_CtorDefault(InputStream *this)

{
  Stream_CtorDefault((Stream *)this);
  this->pVtable = PTR_vtable_InputStream_functions_001179bc;
  return this;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x001178ec
// Existing name: InputStream_CtorFromMemory
// Exact native signature: InputStream * __stdcall InputStream_CtorFromMemory(InputStream * this, void * data, int size)
// Body: 0x001178ec..0x00117933
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00117b34", "name": "InputDataStream_CtorFromMemory"}]
// callees: [{"address": "001174b8", "name": "Stream_CtorFromMemory"}]
// refs: ["0x0000f660<0x0013af18", "0x001174b8", "0x00117934", "0x0013af18<0x00117934"]


// Construct an input stream by deep-copying raw memory with sentinel-inclusive size.

InputStream * InputStream_CtorFromMemory(InputStream *this,void *data,int size)

{
  Stream_CtorFromMemory((Stream *)this,data,size);
  this->pVtable = PTR_vtable_InputStream_functions_00117934;
  return this;
}


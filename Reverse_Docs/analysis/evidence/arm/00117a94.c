// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00117a94
// Existing name: InputStream_SetData
// Exact native signature: void __stdcall InputStream_SetData(InputStream * this, void * data, int bytes)
// Body: 0x00117a94..0x00117b33
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0000dc98", "name": "MyClientSession_HandleResponse"}]
// callees: [{"address": "000a7578", "name": "AllocateMemory"}, {"address": "000a7670", "name": "CopyMemory"}, {"address": "000a764c", "name": "FreeMemory"}]
// refs: ["0x000a7578", "0x000a764c", "0x000a7670", "0x00117ad8", "0x00117b2c"]


// Replace owned data, store size = bytes + 1, reset cursor, and copy exactly bytes. The added
// sentinel makes every payload byte readable.

void InputStream_SetData(InputStream *this,void *data,int bytes)

{
  void *pvVar1;
  
  if (this->pBuffer != (void *)0x0) {
    FreeMemory(this->pBuffer);
    this->pBuffer = (void *)0x0;
  }
  this->nSize = bytes + 1;
  this->nPosition = 0;
  if (0 < this->nSize) {
    pvVar1 = AllocateMemory(this->nSize);
    this->pBuffer = pvVar1;
    CopyMemory(this->pBuffer,data,bytes);
  }
  return;
}


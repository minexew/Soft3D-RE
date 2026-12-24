// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x001179fc
// Existing name: InputStream_Read
// Exact native signature: int __stdcall InputStream_Read(InputStream * this, void * destination, int bytes)
// Body: 0x001179fc..0x00117a93
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0000dc98", "name": "MyClientSession_HandleResponse"}, {"address": "00048314", "name": "MyGameUnitMgr_LoadUnitState"}, {"address": "0002f864", "name": "Scene_LoadSave"}]
// callees: [{"address": "000a7670", "name": "CopyMemory"}]
// refs: ["0x000a7670", "0x00117a44", "0x00117a88"]


// Copy raw bytes only when position + bytes < size, then advance. Otherwise return S3D_ACCESS
// without advancing.

int InputStream_Read(InputStream *this,void *destination,int bytes)

{
  int local_20;
  
  if (this->nPosition + bytes < this->nSize) {
    CopyMemory(destination,(void *)((int)this->pBuffer + this->nPosition),bytes);
    this->nPosition = this->nPosition + bytes;
    local_20 = 0;
  }
  else {
    local_20 = 5;
  }
  return local_20;
}


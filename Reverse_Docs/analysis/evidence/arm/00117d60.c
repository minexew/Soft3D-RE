// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00117d60
// Existing name: InputStream_ReadInt16BE
// Exact native signature: int __stdcall InputStream_ReadInt16BE(InputStream * this, short * value)
// Body: 0x00117d60..0x00117e17
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00071f98", "name": "EventTrigger_LoadState"}, {"address": "00117f18", "name": "InputStream_ReadWideString"}, {"address": "0000dc98", "name": "MyClientSession_HandleResponse"}, {"address": "00048314", "name": "MyGameUnitMgr_LoadUnitState"}, {"address": "0003276c", "name": "Things_LoadState"}]
// callees: []
// refs: ["0x00117da0", "0x00117e0c"]


// InputStream signed 16-bit big-endian read: unsigned bytes form (b0<<8)|b1, STRH stores the low 16
// bits, cursor advances by 2 only on success.

int InputStream_ReadInt16BE(InputStream *this,short *value)

{
  int local_1c;
  
  if (this->nPosition + 2 < this->nSize) {
    *value = CONCAT11(*(undefined1 *)(this->nPosition + (int)this->pBuffer),
                      *(undefined1 *)((int)this->pBuffer + this->nPosition + 1));
    this->nPosition = this->nPosition + 2;
    local_1c = 0;
  }
  else {
    local_1c = 5;
  }
  return local_1c;
}


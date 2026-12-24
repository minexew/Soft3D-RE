// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00117cd8
// Existing name: InputStream_ReadByte
// Exact native signature: int __stdcall InputStream_ReadByte(InputStream * this, byte * value)
// Body: 0x00117cd8..0x00117d5f
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0003276c", "name": "Things_LoadState"}, {"address": "00025eac", "name": "VisUnit_LoadState"}]
// callees: []
// refs: ["0x00117d18", "0x00117d54"]


// Read one raw byte.

int InputStream_ReadByte(InputStream *this,byte *value)

{
  int local_1c;
  
  if (this->nPosition + 1 < this->nSize) {
    *value = *(byte *)(this->nPosition + (int)this->pBuffer);
    this->nPosition = this->nPosition + 1;
    local_1c = 0;
  }
  else {
    local_1c = 5;
  }
  return local_1c;
}


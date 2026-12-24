// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00117c44
// Existing name: InputStream_ReadBool
// Exact native signature: int __stdcall InputStream_ReadBool(InputStream * this, bool * value)
// Body: 0x00117c44..0x00117cd7
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00078a28", "name": "CameraTrigger_LoadState"}, {"address": "00025eac", "name": "VisUnit_LoadState"}]
// callees: []
// refs: ["0x00117c84", "0x00117ccc"]


// Read one byte and convert zero/nonzero to bool.

int InputStream_ReadBool(InputStream *this,bool *value)

{
  int local_1c;
  
  if (this->nPosition + 1 < this->nSize) {
    *value = *(char *)(this->nPosition + (int)this->pBuffer) != '\0';
    this->nPosition = this->nPosition + 1;
    local_1c = 0;
  }
  else {
    local_1c = 5;
  }
  return local_1c;
}


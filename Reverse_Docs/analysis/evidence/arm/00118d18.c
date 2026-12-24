// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00118d18
// Existing name: OutputStream_WriteBool
// Exact native signature: int __stdcall OutputStream_WriteBool(OutputStream * this, byte value)
// Body: 0x00118d18..0x00118de7
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00078940", "name": "CameraTrigger_SaveState"}, {"address": "000263b8", "name": "VisUnit_SaveState"}]
// callees: [{"address": "00118b08", "name": "OutputStream_Reserve"}]
// refs: ["0x00118b08", "0x00118d34", "0x00118d78", "0x00118dd4"]


// Write one boolean byte.

int OutputStream_WriteBool(OutputStream *this,byte value)

{
  int iVar1;
  
  do {
    if (this->nPosition + 1 < this->nCapacity) {
      *(byte *)(this->nPosition + (int)this->pBuffer) = value;
      this->nPosition = this->nPosition + 1;
      if (this->nSize <= this->nPosition) {
        this->nSize = this->nPosition + 1;
      }
      return 0;
    }
    iVar1 = OutputStream_Reserve(this,1);
  } while (iVar1 == 0);
  return iVar1;
}


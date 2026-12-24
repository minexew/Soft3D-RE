// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x001191e8
// Existing name: OutputStream_WriteFixedBE
// Exact native signature: int __stdcall OutputStream_WriteFixedBE(OutputStream * this, Fixed value)
// Body: 0x001191e8..0x0011936b
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00078940", "name": "CameraTrigger_SaveState"}, {"address": "0011936c", "name": "OutputStream_WriteVec2BE"}, {"address": "00119400", "name": "OutputStream_WriteVec3BE"}, {"address": "001194cc", "name": "OutputStream_WriteVec4BE"}, {"address": "000263b8", "name": "VisUnit_SaveState"}]
// callees: [{"address": "00118b08", "name": "OutputStream_Reserve"}]
// refs: ["0x00118b08", "0x00119200", "0x00119244", "0x00119358"]


// Write a big-endian 16.16 fixed-point word.

int OutputStream_WriteFixedBE(OutputStream *this,Fixed value)

{
  int iVar1;
  
  do {
    if (this->nPosition + 4 < this->nCapacity) {
      *(char *)(this->nPosition + (int)this->pBuffer) = (char)((uint)value >> 0x18);
      *(char *)((int)this->pBuffer + this->nPosition + 1) = (char)((uint)value >> 0x10);
      *(char *)((int)this->pBuffer + this->nPosition + 2) = (char)((uint)value >> 8);
      *(char *)((int)this->pBuffer + this->nPosition + 3) = (char)value;
      this->nPosition = this->nPosition + 4;
      if (this->nSize <= this->nPosition) {
        this->nSize = this->nPosition + 1;
      }
      return 0;
    }
    iVar1 = OutputStream_Reserve(this,4);
  } while (iVar1 == 0);
  return iVar1;
}


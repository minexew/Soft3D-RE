// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0011800c
// Existing name: InputStream_ReadFixedBE
// Exact native signature: int __stdcall InputStream_ReadFixedBE(InputStream * this, Fixed * value)
// Body: 0x0011800c..0x0011810b
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00078a28", "name": "CameraTrigger_LoadState"}, {"address": "0011810c", "name": "InputStream_ReadVec2BE"}, {"address": "00118190", "name": "InputStream_ReadVec3BE"}, {"address": "00118244", "name": "InputStream_ReadVec4BE"}, {"address": "00025eac", "name": "VisUnit_LoadState"}]
// callees: []
// refs: ["0x0011804c", "0x00118100"]


// Read a big-endian 16.16 fixed-point word.

int InputStream_ReadFixedBE(InputStream *this,Fixed *value)

{
  int local_1c;
  
  if (this->nPosition + 4 < this->nSize) {
    *value = (uint)*(byte *)(this->nPosition + (int)this->pBuffer) << 0x18 |
             (uint)*(byte *)((int)this->pBuffer + this->nPosition + 1) << 0x10 |
             (uint)*(byte *)((int)this->pBuffer + this->nPosition + 2) << 8 |
             (uint)*(byte *)((int)this->pBuffer + this->nPosition + 3);
    this->nPosition = this->nPosition + 4;
    local_1c = 0;
  }
  else {
    local_1c = 5;
  }
  return local_1c;
}


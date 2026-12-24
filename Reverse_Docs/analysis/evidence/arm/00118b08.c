// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00118b08
// Existing name: OutputStream_Reserve
// Exact native signature: int __stdcall OutputStream_Reserve(OutputStream * this, int bytes)
// Body: 0x00118b08..0x00118be3
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00118a2c", "name": "OutputStream_Write"}, {"address": "00118d18", "name": "OutputStream_WriteBool"}, {"address": "00118de8", "name": "OutputStream_WriteByte"}, {"address": "001191e8", "name": "OutputStream_WriteFixedBE"}, {"address": "00118eb8", "name": "OutputStream_WriteInt16BE"}, {"address": "00118fcc", "name": "OutputStream_WriteInt32BE"}]
// callees: [{"address": "000a7578", "name": "AllocateMemory"}, {"address": "000a7670", "name": "CopyMemory"}, {"address": "000a764c", "name": "FreeMemory"}]
// refs: ["0x000a7578", "0x000a764c", "0x000a7670", "0x00118b64", "0x00118ba8", "0x00118bd0", "0x00118bd8"]


// Grow capacity by twice the requested byte count, plus one when that would not change capacity.
// Return S3D_MEMORY on allocation failure.

int OutputStream_Reserve(OutputStream *this,int bytes)

{
  void *pvVar1;
  void *source;
  int local_2c;
  int local_28;
  
  source = this->pBuffer;
  local_28 = this->nCapacity + bytes * 2;
  if (this->nCapacity == local_28) {
    local_28 = local_28 + 1;
  }
  pvVar1 = AllocateMemory(local_28);
  this->pBuffer = pvVar1;
  CopyMemory(this->pBuffer,source,this->nCapacity);
  if (this->pBuffer == (void *)0x0) {
    local_2c = 4;
  }
  else {
    this->nCapacity = local_28;
    if (source != (void *)0x0) {
      FreeMemory(source);
    }
    local_2c = 0;
  }
  return local_2c;
}


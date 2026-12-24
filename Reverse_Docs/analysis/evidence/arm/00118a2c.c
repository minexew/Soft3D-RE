// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00118a2c
// Existing name: OutputStream_Write
// Exact native signature: int __stdcall OutputStream_Write(OutputStream * this, void * source, int bytes)
// Body: 0x00118a2c..0x00118b07
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0000d860", "name": "MyClientSession_Ctor"}, {"address": "0000d5f8", "name": "MyClientSession_CtorDuplicate"}, {"address": "0000e58c", "name": "MyClientSession_SendEncryptedRequest"}, {"address": "0000eb48", "name": "MyClientSession_SendKeyRequest"}, {"address": "0000ebd0", "name": "MyClientSession_SendServiceRequest"}, {"address": "0000ea8c", "name": "MyClientSession_SendVerificationRequest"}, {"address": "00047cdc", "name": "MyGameUnitMgr_SaveState"}, {"address": "00118ccc", "name": "OutputStream_Append"}, {"address": "00118c18", "name": "OutputStream_Assign"}, {"address": "00118c60", "name": "OutputStream_CopyFrom"}, {"address": "00119150", "name": "OutputStream_WriteWideString"}, {"address": "0002ff34", "name": "Scene_SaveSave"}]
// callees: [{"address": "000a7670", "name": "CopyMemory"}, {"address": "00118b08", "name": "OutputStream_Reserve"}]
// refs: ["0x000a7670", "0x00118a48", "0x00118a90", "0x00118af4", "0x00118b08"]


// Verified output raw write and sentinel growth.
// Grows while position+bytes>=capacity, copies bytes, advances position, then sets size=position+1
// whenever position>=old size. Portable checks negative/null inputs and preserves old allocation on
// failure.

int OutputStream_Write(OutputStream *this,void *source,int bytes)

{
  int iVar1;
  
  do {
    if (this->nPosition + bytes < this->nCapacity) {
      CopyMemory((void *)((int)this->pBuffer + this->nPosition),source,bytes);
      this->nPosition = this->nPosition + bytes;
      if (this->nSize <= this->nPosition) {
        this->nSize = this->nPosition + 1;
      }
      return 0;
    }
    iVar1 = OutputStream_Reserve(this,bytes);
  } while (iVar1 == 0);
  return iVar1;
}


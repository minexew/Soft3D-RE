// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00118eb8
// Existing name: OutputStream_WriteInt16BE
// Exact native signature: int __stdcall OutputStream_WriteInt16BE(OutputStream * this, short value)
// Body: 0x00118eb8..0x00118fcb
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000828a0", "name": "Breakable_SaveState"}, {"address": "00071f34", "name": "EventTrigger_SaveState"}, {"address": "0000e58c", "name": "MyClientSession_SendEncryptedRequest"}, {"address": "0000eb48", "name": "MyClientSession_SendKeyRequest"}, {"address": "0000ebd0", "name": "MyClientSession_SendServiceRequest"}, {"address": "0000ea8c", "name": "MyClientSession_SendVerificationRequest"}, {"address": "00047cdc", "name": "MyGameUnitMgr_SaveState"}, {"address": "00119150", "name": "OutputStream_WriteWideString"}, {"address": "0003fa1c", "name": "Pickable_SaveState"}, {"address": "00032544", "name": "Pushable_SaveState"}, {"address": "0002ff34", "name": "Scene_SaveSave"}, {"address": "0003261c", "name": "Things_SaveState"}]
// callees: [{"address": "00118b08", "name": "OutputStream_Reserve"}]
// refs: ["0x00118b08", "0x00118ed4", "0x00118f18", "0x00118fb8"]


// OutputStream signed 16-bit big-endian write: LDRSH/ASR 8 supplies the high byte and STRB
// truncates it; low byte follows; cursor advances by 2 and sentinel size is maintained.

int OutputStream_WriteInt16BE(OutputStream *this,short value)

{
  int iVar1;
  
  do {
    if (this->nPosition + 2 < this->nCapacity) {
      *(char *)(this->nPosition + (int)this->pBuffer) = (char)((ushort)value >> 8);
      *(char *)((int)this->pBuffer + this->nPosition + 1) = (char)value;
      this->nPosition = this->nPosition + 2;
      if (this->nSize <= this->nPosition) {
        this->nSize = this->nPosition + 1;
      }
      return 0;
    }
    iVar1 = OutputStream_Reserve(this,2);
  } while (iVar1 == 0);
  return iVar1;
}


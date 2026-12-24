// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00118fcc
// Existing name: OutputStream_WriteInt32BE
// Exact native signature: int __stdcall OutputStream_WriteInt32BE(OutputStream * this, int value)
// Body: 0x00118fcc..0x0011914f
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0008b35c", "name": "ActTrigger_SaveState"}, {"address": "000828a0", "name": "Breakable_SaveState"}, {"address": "00078940", "name": "CameraTrigger_SaveState"}, {"address": "00076518", "name": "DoorTrigger_SaveState"}, {"address": "000759fc", "name": "Enemy_SaveState"}, {"address": "00071f34", "name": "EventTrigger_SaveState"}, {"address": "000267a0", "name": "GameUnit_SaveState"}, {"address": "00054e98", "name": "HideTrigger_SaveState"}, {"address": "0008f284", "name": "ItemTrigger_SaveState"}, {"address": "00052fb0", "name": "LightTrigger_SaveState"}, {"address": "00047cdc", "name": "MyGameUnitMgr_SaveState"}, {"address": "0003f440", "name": "PickTrigger_SaveState"}, {"address": "0003fa1c", "name": "Pickable_SaveState"}, {"address": "0003d4f4", "name": "Player_SaveState"}, {"address": "0002ff34", "name": "Scene_SaveSave"}, {"address": "000299c4", "name": "StayBox_SaveState"}, {"address": "000948c0", "name": "TalkTrigger_SaveState"}, {"address": "0003261c", "name": "Things_SaveState"}, {"address": "000263b8", "name": "VisUnit_SaveState"}]
// callees: [{"address": "00118b08", "name": "OutputStream_Reserve"}]
// refs: ["0x00118b08", "0x00118fe4", "0x00119028", "0x0011913c"]


// OutputStream signed 32-bit big-endian write: ASR 24/16/8 followed by STRB emits high to low
// bytes; cursor advances by 4 and sentinel size is maintained.

int OutputStream_WriteInt32BE(OutputStream *this,int value)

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


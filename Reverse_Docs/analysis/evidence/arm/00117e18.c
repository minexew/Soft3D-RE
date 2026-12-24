// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00117e18
// Existing name: InputStream_ReadInt32BE
// Exact native signature: int __stdcall InputStream_ReadInt32BE(InputStream * this, int * value)
// Body: 0x00117e18..0x00117f17
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0008b3f8", "name": "ActTrigger_LoadState"}, {"address": "00082918", "name": "Breakable_LoadState"}, {"address": "00078a28", "name": "CameraTrigger_LoadState"}, {"address": "000765cc", "name": "DoorTrigger_LoadState"}, {"address": "00075a68", "name": "Enemy_LoadState"}, {"address": "00071f98", "name": "EventTrigger_LoadState"}, {"address": "00026334", "name": "GameUnit_LoadState"}, {"address": "00054f2c", "name": "HideTrigger_LoadState"}, {"address": "0008f308", "name": "ItemTrigger_LoadState"}, {"address": "00053000", "name": "LightTrigger_LoadState"}, {"address": "0000dc98", "name": "MyClientSession_HandleResponse"}, {"address": "00048314", "name": "MyGameUnitMgr_LoadUnitState"}, {"address": "0003f4c0", "name": "PickTrigger_LoadState"}, {"address": "0003fa94", "name": "Pickable_LoadState"}, {"address": "0003d278", "name": "Player_LoadState"}, {"address": "0002f864", "name": "Scene_LoadSave"}, {"address": "00029a10", "name": "StayBox_LoadState"}, {"address": "00094a68", "name": "TalkTrigger_LoadState"}, {"address": "0003276c", "name": "Things_LoadState"}, {"address": "00025eac", "name": "VisUnit_LoadState"}]
// callees: []
// refs: ["0x00117e58", "0x00117f0c"]


// InputStream signed 32-bit big-endian read: unsigned bytes form (b0<<24)|(b1<<16)|(b2<<8)|b3;
// cursor advances by 4 only on success.

int InputStream_ReadInt32BE(InputStream *this,int *value)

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


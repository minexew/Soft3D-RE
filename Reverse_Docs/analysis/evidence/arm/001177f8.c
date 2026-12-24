// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x001177f8
// Existing name: Stream_Seek
// Exact native signature: int __stdcall Stream_Seek(Stream * this, int offset, int whence)
// Body: 0x001177f8..0x001178eb
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0000dc98", "name": "MyClientSession_HandleResponse"}, {"address": "0003d278", "name": "Player_LoadState"}, {"address": "0002f864", "name": "Scene_LoadSave"}]
// callees: []
// refs: ["0x00117844", "0x00117854", "0x00117860", "0x00117878", "0x0011789c", "0x001178c0", "0x001178e0"]


// Verified stream seek rules.
// Origins 0/1/2 select offset, position+offset, size+offset. Invalid origin returns 2. Destination
// must be signed nonnegative and strictly less than stored size, otherwise returns 5 without
// updating.

int Stream_Seek(Stream *this,int offset,int whence)

{
  int local_24;
  int local_20;
  
  if (whence == 1) {
    local_20 = this->nPosition + offset;
LAB_0011789c:
    if ((local_20 < this->nSize) && (-1 < local_20)) {
      this->nPosition = local_20;
      local_24 = 0;
    }
    else {
      local_24 = 5;
    }
  }
  else {
    if (whence < 2) {
      if (whence == 0) {
        local_20 = offset;
        goto LAB_0011789c;
      }
    }
    else if (whence == 2) {
      local_20 = this->nSize + offset;
      goto LAB_0011789c;
    }
    local_24 = 2;
  }
  return local_24;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00117f18
// Existing name: InputStream_ReadWideString
// Exact native signature: int __stdcall InputStream_ReadWideString(InputStream * this, wchar16 * destination, int capacity)
// Body: 0x00117f18..0x0011800b
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00082918", "name": "Breakable_LoadState"}, {"address": "0003fa94", "name": "Pickable_LoadState"}, {"address": "000325ac", "name": "Pushable_LoadState"}, {"address": "0002f864", "name": "Scene_LoadSave"}, {"address": "0003276c", "name": "Things_LoadState"}, {"address": "00025eac", "name": "VisUnit_LoadState"}]
// callees: [{"address": "000a7670", "name": "CopyMemory"}, {"address": "000a76dc", "name": "FillMemory"}, {"address": "00117d60", "name": "InputStream_ReadInt16BE"}]
// refs: ["0x000a7670", "0x000a76dc", "0x00117d60", "0x00117f60", "0x00117f80", "0x00117fbc", "0x00118000"]


// Read a big-endian signed byte count, compare it directly with character capacity, clear the
// destination, then copy raw UTF-16 code units without a terminator appended by the format.

int InputStream_ReadWideString(InputStream *this,wchar16 *destination,int capacity)

{
  int local_28;
  short local_1e;
  int local_1c;
  wchar16 *local_18;
  InputStream *local_14;
  
  local_1c = capacity;
  local_18 = destination;
  local_14 = this;
  local_28 = InputStream_ReadInt16BE(this,&local_1e);
  if (local_28 == 0) {
    if ((local_1c < local_1e) || (local_1e < 0)) {
      local_28 = 5;
    }
    else {
      FillMemory(local_18,0,local_1c << 1);
      if (local_1e == 0) {
        local_28 = 0;
      }
      else {
        CopyMemory(local_18,(void *)((int)local_14->pBuffer + local_14->nPosition),(int)local_1e);
        local_14->nPosition = local_14->nPosition + (int)local_1e;
        local_28 = 0;
      }
    }
  }
  return local_28;
}


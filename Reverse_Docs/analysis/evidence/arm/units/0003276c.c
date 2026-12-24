// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0003276c
// Existing name: Things_LoadState
// Exact native signature: void __stdcall Things_LoadState(Things * this, InputStream * stream)
// Body: 0x0003276c..0x000328bb
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00082918", "name": "Breakable_LoadState"}, {"address": "0003fa94", "name": "Pickable_LoadState"}, {"address": "000325ac", "name": "Pushable_LoadState"}]
// callees: [{"address": "00117cd8", "name": "InputStream_ReadByte"}, {"address": "00117d60", "name": "InputStream_ReadInt16BE"}, {"address": "00117e18", "name": "InputStream_ReadInt32BE"}, {"address": "00117f18", "name": "InputStream_ReadWideString"}, {"address": "000db9e0", "name": "Things_LoadAlternateModel"}, {"address": "000dbb70", "name": "Things_SetAlternateAnimation"}, {"address": "00025eac", "name": "VisUnit_LoadState"}]
// refs: ["0x00025eac", "0x000327f8", "0x00032858", "0x000db9e0", "0x000dbb70", "0x00117cd8", "0x00117d60", "0x00117e18", "0x00117f18"]


void Things_LoadState(Things *this,InputStream *stream)

{
  wchar16 awStack_420 [256];
  wchar16 awStack_220 [259];
  byte local_19;
  InputStream *local_18;
  Things *local_14;
  
  local_18 = stream;
  local_14 = this;
  VisUnit_LoadState((VisUnit *)this,stream);
  local_19 = 0;
  InputStream_ReadByte(local_18,&local_19);
  if (local_19 != 0) {
    InputStream_ReadWideString(local_18,awStack_220,0x100);
    InputStream_ReadWideString(local_18,awStack_420,0x100);
    Things_LoadAlternateModel(local_14,awStack_220,awStack_420);
  }
  InputStream_ReadByte(local_18,&local_19);
  if (local_19 != 0) {
    InputStream_ReadWideString(local_18,awStack_220,0x100);
    InputStream_ReadWideString(local_18,awStack_420,0x100);
    Things_SetAlternateAnimation(local_14,awStack_220,awStack_420);
  }
  InputStream_ReadInt32BE(local_18,&local_14->nDestroying);
  InputStream_ReadInt16BE(local_18,&local_14->nDestructionDuration);
  InputStream_ReadInt16BE(local_18,&local_14->nDestructionTimer);
  InputStream_ReadInt32BE(local_18,&local_14->nSerialized67c);
  return;
}


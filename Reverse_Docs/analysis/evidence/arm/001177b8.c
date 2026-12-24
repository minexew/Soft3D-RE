// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x001177b8
// Existing name: Stream_IsEnd
// Exact native signature: bool __stdcall Stream_IsEnd(Stream * this)
// Body: 0x001177b8..0x001177f7
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00048314", "name": "MyGameUnitMgr_LoadUnitState"}]
// callees: []
// refs: []


// Return true when cursor is at or beyond stored size minus one.

bool Stream_IsEnd(Stream *this)

{
  return this->nSize + -1 <= this->nPosition;
}


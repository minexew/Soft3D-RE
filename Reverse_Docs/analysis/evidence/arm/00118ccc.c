// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00118ccc
// Existing name: OutputStream_Append
// Exact native signature: void __stdcall OutputStream_Append(OutputStream * this, OutputStream * other)
// Body: 0x00118ccc..0x00118d17
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "00118a2c", "name": "OutputStream_Write"}]
// refs: ["0x00118a2c"]


// Verified append stored-size quirk.
// Sets position=size-1 and writes the other stored size including sentinel. Empty+empty leaves
// size=0, position=-1, capacity=0. Nonempty append to empty underflows native destination; portable
// clamps only that unsafe case.

void OutputStream_Append(OutputStream *this,OutputStream *other)

{
  this->nPosition = this->nSize + -1;
  OutputStream_Write(this,other->pBuffer,other->nSize);
  return;
}


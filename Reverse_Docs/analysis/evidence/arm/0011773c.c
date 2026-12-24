// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0011773c
// Existing name: Stream_GetSize
// Exact native signature: int __stdcall Stream_GetSize(Stream * this)
// Body: 0x0011773c..0x00117767
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0000e58c", "name": "MyClientSession_SendEncryptedRequest"}]
// callees: []
// refs: []


// Return stored size minus one, the readable/written byte count.

int Stream_GetSize(Stream *this)

{
  return this->nSize + -1;
}


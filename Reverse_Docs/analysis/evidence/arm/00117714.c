// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00117714
// Existing name: Stream_GetData
// Exact native signature: void * __stdcall Stream_GetData(Stream * this)
// Body: 0x00117714..0x0011773b
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0000e58c", "name": "MyClientSession_SendEncryptedRequest"}]
// callees: []
// refs: []


// Return the owned buffer address.

void * Stream_GetData(Stream *this)

{
  return this->pBuffer;
}


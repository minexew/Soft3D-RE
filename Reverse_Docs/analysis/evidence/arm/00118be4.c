// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00118be4
// Existing name: OutputStream_Clear
// Exact native signature: void __stdcall OutputStream_Clear(OutputStream * this)
// Body: 0x00118be4..0x00118c17
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0000e710", "name": "MyClientSession_BeginRequest"}, {"address": "0000e58c", "name": "MyClientSession_SendEncryptedRequest"}, {"address": "00118c18", "name": "OutputStream_Assign"}]
// callees: []
// refs: []


// Reset logical size and cursor to zero without releasing capacity.

void OutputStream_Clear(OutputStream *this)

{
  this->nSize = 0;
  this->nPosition = 0;
  return;
}


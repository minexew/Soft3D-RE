// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00117768
// Existing name: Stream_IsValid
// Exact native signature: int __stdcall Stream_IsValid(Stream * this)
// Body: 0x00117768..0x001177b7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: []
// refs: ["0x001177a4", "0x001177ac"]


// Return true when a buffer exists or stored size is zero. Empty and missing-file streams therefore
// report valid.

int Stream_IsValid(Stream *this)

{
  int local_18;
  
  local_18 = 0;
  if ((this->pBuffer != (void *)0x0) || (this->nSize == 0)) {
    local_18 = 1;
  }
  return local_18;
}


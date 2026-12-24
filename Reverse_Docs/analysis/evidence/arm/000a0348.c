// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000a0348
// Existing name: S3dFilePak_GetEntryCount
// Exact native signature: int __stdcall S3dFilePak_GetEntryCount(s3dFilePak * this)
// Body: 0x000a0348..0x000a036f
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: []
// callees: []
// refs: []


int S3dFilePak_GetEntryCount(s3dFilePak *this)

{
  return (int)this->nEntryCount;
}


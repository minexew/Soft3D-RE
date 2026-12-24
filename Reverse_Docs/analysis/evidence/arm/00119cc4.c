// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00119cc4
// Existing name: OutputFileStream_Flush
// Exact native signature: int __stdcall OutputFileStream_Flush(OutputFileStream * this)
// Body: 0x00119cc4..0x00119d23
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0002ff34", "name": "Scene_SaveSave"}]
// callees: [{"address": "000ab974", "name": "WriteIoFile"}]
// refs: ["0x000ab974", "0x00119cf4", "0x00119d18"]


// Verified output file flush sentinel behavior.
// Tests only IO pointer +0x14, not open flag +0x18. Writes stored size including sentinel, ignores
// the write result, and returns zero; null IO pointer returns 3. Portable uses the open flag to
// avoid failed-open native writes.

int OutputFileStream_Flush(OutputFileStream *this)

{
  int local_18;
  
  if (this->pFile == (s3dIO *)0x0) {
    local_18 = 3;
  }
  else {
    WriteIoFile(this->pFile,this->pBuffer,this->nSize);
    local_18 = 0;
  }
  return local_18;
}


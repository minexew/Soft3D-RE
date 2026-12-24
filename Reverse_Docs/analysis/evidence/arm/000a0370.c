// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000a0370
// Existing name: S3dFilePak_SetEngine
// Exact native signature: void __stdcall S3dFilePak_SetEngine(s3dFilePak * this, void * engine)
// Body: 0x000a0370..0x000a03bb
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "0000f350", "name": "S3dBase_SetEngine"}, {"address": "0009b3ac", "name": "S3dLog_SetEngine"}]
// refs: ["0x0000f350", "0x0009b3ac"]


void S3dFilePak_SetEngine(s3dFilePak *this,void *engine)

{
  S3dBase_SetEngine(&(this->file).base,engine);
  S3dBase_SetEngine(&this->base,engine);
  S3dLog_SetEngine(&this->log,engine);
  return;
}


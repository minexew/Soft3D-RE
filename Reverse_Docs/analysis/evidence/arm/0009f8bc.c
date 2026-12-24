// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0009f8bc
// Existing name: S3dFilePak_Ctor
// Exact native signature: s3dFilePak * __stdcall S3dFilePak_Ctor(s3dFilePak * this)
// Body: 0x0009f8bc..0x0009f963
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000f3450", "name": "ResManager_Ctor"}]
// callees: [{"address": "0000f258", "name": "S3dBase_Ctor"}, {"address": "0000f21c", "name": "S3dIO_Ctor"}, {"address": "0000f1b4", "name": "S3dLog_Ctor"}]
// refs: ["0x0000f1b4", "0x0000f21c", "0x0000f258", "0x0009f964", "0x0009fa38<0x00146620", "0x0013e620", "0x00146620<0x0009f964"]


// s3dFilePak is 0x48 bytes: s3dBase +0x00 (8), s3dIO +0x08 (12), archive state +0x14..0x33, s3dLog
// +0x34 (20).

s3dFilePak * S3dFilePak_Ctor(s3dFilePak *this)

{
  S3dBase_Ctor(&this->base);
  (this->base).vtable = PTR_vtable_s3dFilePak_functions_0009f964;
  S3dIO_Ctor(&this->file);
  this->allocationBase = (undefined *)0x0;
  this->nEntryCount = 0;
  this->nSelectedEntryIndex = -1;
  S3dLog_Ctor(&this->log);
  return this;
}


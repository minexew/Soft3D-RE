// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0009fdf8
// Existing name: S3dFilePak_Close
// Exact native signature: void __stdcall S3dFilePak_Close(s3dFilePak * this)
// Body: 0x0009fdf8..0x0009fe5f
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000f3a74", "name": "ResManager_DeletingDtor"}, {"address": "000f3bf4", "name": "ResManager_Dtor"}, {"address": "0009fb08", "name": "S3dFilePak_DeletingDtor"}, {"address": "0009fa38", "name": "S3dFilePak_Dtor"}]
// callees: [{"address": "000ab4a8", "name": "CloseIoFile"}, {"address": "000a764c", "name": "FreeMemory"}]
// refs: ["0x0009fe40", "0x000a764c", "0x000ab4a8"]


void S3dFilePak_Close(s3dFilePak *this)

{
  if (this->allocationBase != (undefined *)0x0) {
    FreeMemory(this->allocationBase);
    this->allocationBase = (undefined *)0x0;
    CloseIoFile(&this->file);
  }
  this->nSelectedEntryIndex = -1;
  this->nEntryCount = 0;
  return;
}


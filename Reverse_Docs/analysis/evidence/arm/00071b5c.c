// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00071b5c
// Existing name: OpenGameResourceArchive
// Exact native signature: void __stdcall OpenGameResourceArchive(void * manager, wchar16 * fileName)
// Body: 0x00071b5c..0x00071b8f
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0006ebc0", "name": "GameEngine_Init"}]
// callees: [{"address": "0009fbd8", "name": "S3dFilePak_Open"}]
// refs: ["0x0009fbd8"]


void OpenGameResourceArchive(void *manager,wchar16 *fileName)

{
  S3dFilePak_Open((s3dFilePak *)((int)manager + 0x28),fileName,0);
  return;
}


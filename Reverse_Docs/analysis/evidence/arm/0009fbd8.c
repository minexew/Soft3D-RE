// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0009fbd8
// Existing name: S3dFilePak_Open
// Exact native signature: int __stdcall S3dFilePak_Open(s3dFilePak * this, wchar16 * fileName, uint loadIntoMemory)
// Body: 0x0009fbd8..0x0009fdf3
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00071b5c", "name": "OpenGameResourceArchive"}]
// callees: [{"address": "000a7578", "name": "AllocateMemory"}, {"address": "000ab4a8", "name": "CloseIoFile"}, {"address": "00098bd4", "name": "CopyWideString"}, {"address": "000a764c", "name": "FreeMemory"}, {"address": "000ac628", "name": "OpenIoFile"}, {"address": "000ab864", "name": "ReadIoFile"}, {"address": "000ab7d0", "name": "ReadIoFileElements"}, {"address": "000ab068", "name": "ResolveGamePath"}, {"address": "000ab600", "name": "SeekIoFile"}, {"address": "000ab69c", "name": "TellIoFile"}]
// refs: ["0x00098bd4", "0x0009fc1c", "0x0009fc5c", "0x0009fca0", "0x0009fd0c", "0x0009fd60", "0x0009fdd4", "0x0009fde8", "0x0009fdf4", "0x000a7578", "0x000a764c", "0x000ab068", "0x000ab4a8", "0x000ab600", "0x000ab69c", "0x000ab7d0", "0x000ab864", "0x000ac628", "0x0013e610", "0x00146610<0x0009fdf4"]


// Verified SPK open and storage modes.
// Signed 16-bit count, native 68-byte entries with 64-byte paths and little-endian absolute
// offsets. Streaming keeps file open; memory-resident reads whole archive and closes. Native
// statuses 0/3/4/8 and unchecked streaming reads are preserved.

int S3dFilePak_Open(s3dFilePak *this,wchar16 *fileName,uint loadIntoMemory)

{
  s3dFilePak *psVar1;
  uint uVar2;
  undefined *puVar3;
  int status;
  wchar16 resolvedPath [258];
  uint memoryResident;
  wchar16 *archivePath;
  s3dFilePak *archive;
  
  memoryResident = loadIntoMemory;
  archivePath = fileName;
  archive = this;
  if (this->allocationBase != (undefined *)0x0) {
    FreeMemory(this->allocationBase);
    archive->allocationBase = (undefined *)0x0;
  }
  CopyWideString(resolvedPath,archivePath);
  ResolveGamePath(resolvedPath);
  uVar2 = OpenIoFile(&archive->file,resolvedPath,(wchar16 *)PTR_DAT_0009fdf4);
  if (uVar2 == 0) {
    status = 3;
  }
  else {
    SeekIoFile(&archive->file,0,2);
    psVar1 = archive;
    uVar2 = TellIoFile(&archive->file);
    psVar1->dwArchiveSize = uVar2;
    if (archive->dwArchiveSize == 0xffffffff) {
      status = 8;
    }
    else {
      archive->dwMemoryResident = memoryResident;
      SeekIoFile(&archive->file,0,0);
      psVar1 = archive;
      if (archive->dwMemoryResident == 0) {
        ReadIoFileElements(&archive->file,&archive->nEntryCount,2,1);
        psVar1 = archive;
        uVar2 = archive->nEntryCount * 0x44;
        puVar3 = AllocateMemory(uVar2);
        psVar1->allocationBase = puVar3;
        ReadIoFile(&archive->file,archive->allocationBase,uVar2);
        archive->pEntryTable = (PakEntry *)archive->allocationBase;
      }
      else {
        puVar3 = AllocateMemory(archive->dwArchiveSize);
        psVar1->allocationBase = puVar3;
        if (archive->allocationBase == (undefined *)0x0) {
          CloseIoFile(&archive->file);
          return 4;
        }
        ReadIoFile(&archive->file,archive->allocationBase,archive->dwArchiveSize);
        CloseIoFile(&archive->file);
        archive->nEntryCount = *(short *)archive->allocationBase;
        archive->pEntryTable = (PakEntry *)(archive->allocationBase + 2);
      }
      archive->nSelectedEntryIndex = -1;
      status = 0;
    }
  }
  return status;
}


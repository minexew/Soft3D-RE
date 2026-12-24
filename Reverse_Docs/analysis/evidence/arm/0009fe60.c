// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0009fe60
// Existing name: S3dFilePak_Select
// Exact native signature: int __stdcall S3dFilePak_Select(s3dFilePak * this, wchar16 * entryName)
// Body: 0x0009fe60..0x000a00e7
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0009639c", "name": "DebugConsole_LoadMapSpawn"}, {"address": "0006ebc0", "name": "GameEngine_Init"}, {"address": "000defdc", "name": "LoadBaseFontResource"}, {"address": "00046750", "name": "LoadEnemyInfoSdt"}, {"address": "00046288", "name": "LoadGameItemSdt"}, {"address": "00045d98", "name": "LoadItemDataSdt"}, {"address": "0010bdfc", "name": "LoadS3dStyleResource"}, {"address": "00115184", "name": "LoadSaiResource"}, {"address": "00114b30", "name": "LoadSauResource"}, {"address": "000df514", "name": "LoadSbnFontResource"}, {"address": "0010c174", "name": "LoadSbpMapChunks"}, {"address": "000e8198", "name": "LoadSojResource"}, {"address": "00085ecc", "name": "LoadSplCameraResource"}, {"address": "000f65e0", "name": "LoadStateSdtResource"}, {"address": "000f4ecc", "name": "LoadStrSdtResource"}, {"address": "00134b58", "name": "SimpleScript_LoadFromPak"}, {"address": "000d84a0", "name": "Texture_LoadStx"}]
// callees: [{"address": "0009791c", "name": "CompareAsciiStrings"}, {"address": "00097614", "name": "ConvertUtf16ToAscii"}]
// refs: ["0x00097614", "0x0009791c", "0x0009fe94", "0x0009fec4", "0x0009ff3c", "0x0009ff58", "0x0009ff68", "0x0009ff84", "0x000a003c", "0x000a00c4", "0x000a00dc"]


// Verified SPK binary search and selected bounds.
// Case-sensitive bytewise names; selected start=base+entry offset, end=next entry offset or
// base+archiveSize, position=start. Signed count/index arithmetic and native 68-byte stride are
// used.

int S3dFilePak_Select(s3dFilePak *this,wchar16 *entryName)

{
  int iVar1;
  int iVar2;
  int result;
  byte abStack_68 [68];
  PakEntry *local_24;
  int high;
  int low;
  wchar16 *fileName;
  s3dFilePak *archive;
  
                    // Binary search file in archive
  if (this->allocationBase == (undefined *)0x0) {
    result = 5;
  }
  else {
    this->nSelectedEntryIndex = -1;
    low = 0;
    high = this->nEntryCount + -1;
    fileName = entryName;
    archive = this;
    ConvertUtf16ToAscii((char *)abStack_68,entryName);
    while (low <= high) {
      iVar1 = low + high >> 1;
      local_24 = archive->pEntryTable + iVar1;
      iVar2 = CompareAsciiStrings((byte *)local_24,abStack_68);
      if (iVar2 == 0) {
        archive->nSelectedEntryIndex = (short)iVar1;
        break;
      }
      if (iVar2 < 0) {
        low = iVar1 + 1;
      }
      else {
        high = iVar1 + -1;
      }
    }
    if (archive->nSelectedEntryIndex < 0) {
      result = 5;
    }
    else {
      archive->selectedEntryStart = archive->allocationBase + local_24->dwDataOffset;
      if ((int)archive->nSelectedEntryIndex == archive->nEntryCount + -1) {
        archive->selectedEntryEnd = archive->allocationBase + archive->dwArchiveSize;
      }
      else {
        archive->selectedEntryEnd = archive->allocationBase + local_24[1].dwDataOffset;
      }
      archive->currentPosition = archive->selectedEntryStart;
      result = 0;
    }
  }
  return result;
}


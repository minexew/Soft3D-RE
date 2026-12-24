// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000a00e8
// Existing name: S3dFilePak_Seek
// Exact native signature: int __stdcall S3dFilePak_Seek(s3dFilePak * this, int offset, int whence)
// Body: 0x000a00e8..0x000a01ef
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0009639c", "name": "DebugConsole_LoadMapSpawn"}, {"address": "000defdc", "name": "LoadBaseFontResource"}, {"address": "00046750", "name": "LoadEnemyInfoSdt"}, {"address": "00046288", "name": "LoadGameItemSdt"}, {"address": "00045d98", "name": "LoadItemDataSdt"}, {"address": "0010bdfc", "name": "LoadS3dStyleResource"}, {"address": "00115184", "name": "LoadSaiResource"}, {"address": "00114b30", "name": "LoadSauResource"}, {"address": "000df514", "name": "LoadSbnFontResource"}, {"address": "0010c174", "name": "LoadSbpMapChunks"}, {"address": "000e8198", "name": "LoadSojResource"}, {"address": "00085ecc", "name": "LoadSplCameraResource"}, {"address": "000f65e0", "name": "LoadStateSdtResource"}, {"address": "000f4ecc", "name": "LoadStrSdtResource"}, {"address": "00134b58", "name": "SimpleScript_LoadFromPak"}, {"address": "000d84a0", "name": "Texture_LoadStx"}]
// callees: []
// refs: ["0x000a0120", "0x000a0144", "0x000a0168", "0x000a018c", "0x000a01b4", "0x000a01dc", "0x000a01e4"]


int S3dFilePak_Seek(s3dFilePak *this,int offset,int whence)

{
  int result;
  
  if (this->nSelectedEntryIndex == -1) {
    result = 5;
  }
  else {
    if (whence == 0) {
      this->currentPosition = this->selectedEntryStart + offset;
    }
    if (whence == 1) {
      this->currentPosition = this->currentPosition + offset;
    }
    if (whence == 2) {
      this->currentPosition = this->selectedEntryEnd + offset;
    }
    if (this->currentPosition < this->selectedEntryStart) {
      this->currentPosition = this->selectedEntryStart;
    }
    if (this->selectedEntryEnd < this->currentPosition) {
      this->currentPosition = this->selectedEntryEnd;
    }
    result = 0;
  }
  return result;
}


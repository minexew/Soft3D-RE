// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000a01f0
// Existing name: S3dFilePak_Tell
// Exact native signature: int __stdcall S3dFilePak_Tell(s3dFilePak * this)
// Body: 0x000a01f0..0x000a0243
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000defdc", "name": "LoadBaseFontResource"}, {"address": "00046750", "name": "LoadEnemyInfoSdt"}, {"address": "00046288", "name": "LoadGameItemSdt"}, {"address": "00045d98", "name": "LoadItemDataSdt"}, {"address": "0010bdfc", "name": "LoadS3dStyleResource"}, {"address": "00115184", "name": "LoadSaiResource"}, {"address": "00114b30", "name": "LoadSauResource"}, {"address": "000df514", "name": "LoadSbnFontResource"}, {"address": "0010c174", "name": "LoadSbpMapChunks"}, {"address": "000e8198", "name": "LoadSojResource"}, {"address": "00085ecc", "name": "LoadSplCameraResource"}, {"address": "000f65e0", "name": "LoadStateSdtResource"}, {"address": "000f4ecc", "name": "LoadStrSdtResource"}, {"address": "00134b58", "name": "SimpleScript_LoadFromPak"}, {"address": "000d84a0", "name": "Texture_LoadStx"}]
// callees: []
// refs: ["0x000a0220", "0x000a0238"]


int S3dFilePak_Tell(s3dFilePak *this)

{
  int result;
  
  if (this->nSelectedEntryIndex == -1) {
    result = -1;
  }
  else {
    result = (int)this->currentPosition - (int)this->selectedEntryStart;
  }
  return result;
}


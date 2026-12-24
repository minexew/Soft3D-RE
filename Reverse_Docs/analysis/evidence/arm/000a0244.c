// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000a0244
// Existing name: S3dFilePak_Read
// Exact native signature: int __stdcall S3dFilePak_Read(s3dFilePak * this, void * destination, int requestedBytes)
// Body: 0x000a0244..0x000a0347
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0009639c", "name": "DebugConsole_LoadMapSpawn"}, {"address": "0006ebc0", "name": "GameEngine_Init"}, {"address": "000defdc", "name": "LoadBaseFontResource"}, {"address": "00046750", "name": "LoadEnemyInfoSdt"}, {"address": "00046288", "name": "LoadGameItemSdt"}, {"address": "00045d98", "name": "LoadItemDataSdt"}, {"address": "0010bdfc", "name": "LoadS3dStyleResource"}, {"address": "00115184", "name": "LoadSaiResource"}, {"address": "00114b30", "name": "LoadSauResource"}, {"address": "000df514", "name": "LoadSbnFontResource"}, {"address": "0010c174", "name": "LoadSbpMapChunks"}, {"address": "000e8198", "name": "LoadSojResource"}, {"address": "00085ecc", "name": "LoadSplCameraResource"}, {"address": "000f65e0", "name": "LoadStateSdtResource"}, {"address": "000f4ecc", "name": "LoadStrSdtResource"}, {"address": "00134b58", "name": "SimpleScript_LoadFromPak"}, {"address": "000d84a0", "name": "Texture_LoadStx"}]
// callees: [{"address": "000a7670", "name": "CopyMemory"}, {"address": "000ab864", "name": "ReadIoFile"}, {"address": "000ab600", "name": "SeekIoFile"}]
// refs: ["0x000a027c", "0x000a02b8", "0x000a02e0", "0x000a031c", "0x000a033c", "0x000a7670", "0x000ab600", "0x000ab864"]


// Verified SPK selected-entry read.
// No selection returns 5. If position+requested>end, byte count becomes end-position+1; this
// original off-by-one is intentional. Streaming seek/read results are ignored and position advances
// by computed count.

int S3dFilePak_Read(s3dFilePak *this,void *destination,int requestedBytes)

{
  int result;
  undefined *local_1c;
  
  if (this->nSelectedEntryIndex == -1) {
    result = 5;
  }
  else {
    local_1c = (undefined *)requestedBytes;
    if (this->selectedEntryEnd < this->currentPosition + requestedBytes) {
                    // Original off-by-one: boundary byte count is end-current+1; do not remove the
                    // +1.
      local_1c = this->selectedEntryEnd + (1 - (int)this->currentPosition);
    }
    if (this->dwMemoryResident == 0) {
      SeekIoFile(&this->file,(int)this->currentPosition - (int)this->allocationBase,0);
      ReadIoFile(&this->file,destination,(uint)local_1c);
    }
    else {
      CopyMemory(destination,this->currentPosition,(int)local_1c);
    }
    this->currentPosition = this->currentPosition + (int)local_1c;
    result = 0;
  }
  return result;
}


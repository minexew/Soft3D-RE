// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000b5d98
// Existing name: Raster_InnerLoop02_FlatBlend50
// Exact native signature: void __stdcall Raster_InnerLoop02_FlatBlend50(Raster * this, int * scan)
// Body: 0x000b5d98..0x000b5f2f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000c7e44", "name": "ScreenBlitter_Blend50Rgb565"}]
// refs: ["0x000b5db0", "0x000b5e98", "0x000b5ec4", "0x000b5f18", "0x000b5f28", "0x000c7e44"]


void Raster_InnerLoop02_FlatBlend50(Raster *this,int *scan)

{
  uint16_t *local_20;
  int local_1c;
  int *local_18;
  
  for (local_18 = scan; *local_18 != -99999; local_18 = local_18 + 6) {
    local_1c = *(int *)(this->aRemainingState + 0x334) - *local_18;
    *(int *)(this->aRemainingState + 0x338) =
         *(int *)(this->aRemainingState + 0x338) + *(int *)(this->aRemainingState + 0x33c);
    if (*(int *)(this->aRemainingState + 0x338) < 0) {
      *(int *)(this->aRemainingState + 0x334) =
           *(int *)(this->aRemainingState + 0x334) + *(int *)(this->aRemainingState + 0x344);
    }
    else {
      *(int *)(this->aRemainingState + 0x334) =
           *(int *)(this->aRemainingState + 0x334) + *(int *)(this->aRemainingState + 0x348);
      *(int *)(this->aRemainingState + 0x338) =
           *(int *)(this->aRemainingState + 0x338) - *(int *)(this->aRemainingState + 0x340);
    }
    if (0 < local_1c) {
      local_20 = (uint16_t *)local_18[1];
      do {
        ScreenBlitter_Blend50Rgb565(local_20,(uint16_t *)(this->aRemainingState + 0x3bc));
        local_20 = local_20 + 2;
        local_1c = local_1c + -1;
      } while (local_1c != 0);
    }
  }
  return;
}


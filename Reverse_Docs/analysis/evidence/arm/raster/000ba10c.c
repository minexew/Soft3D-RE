// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000ba10c
// Existing name: Raster_InnerLoop27_DepthFlatBlend50
// Exact native signature: void __stdcall Raster_InnerLoop27_DepthFlatBlend50(Raster * this, int * scan)
// Body: 0x000ba10c..0x000ba2f3
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000c7e44", "name": "ScreenBlitter_Blend50Rgb565"}]
// refs: ["0x000ba124", "0x000ba20c", "0x000ba238", "0x000ba29c", "0x000ba2dc", "0x000ba2ec", "0x000c7e44"]


void Raster_InnerLoop27_DepthFlatBlend50(Raster *this,int *scan)

{
  int local_24;
  uint *local_20;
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
      local_20 = (uint *)local_18[1];
      local_24 = local_18[2];
      do {
        if (*local_20 <= (uint)(local_24 << 8)) {
          ScreenBlitter_Blend50Rgb565
                    ((uint16_t *)local_20,(uint16_t *)(this->aRemainingState + 0x3bc));
        }
        local_20 = local_20 + 1;
        local_24 = local_24 + *(int *)(this->aRemainingState + 0x34c);
        local_1c = local_1c + -1;
      } while (local_1c != 0);
    }
  }
  return;
}


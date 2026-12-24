// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000c36f4
// Existing name: Raster_InnerLoop77_TestWriteFlatBlend50
// Exact native signature: void __stdcall Raster_InnerLoop77_TestWriteFlatBlend50(Raster * this, int * scan)
// Body: 0x000c36f4..0x000c390b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000c7e44", "name": "ScreenBlitter_Blend50Rgb565"}, {"address": "0013a21c", "name": "memcpy"}]
// refs: ["0x000c370c", "0x000c37f4", "0x000c3820", "0x000c38b4", "0x000c38f4", "0x000c3904", "0x000c7e44", "0x0013a21c"]


void Raster_InnerLoop77_TestWriteFlatBlend50(Raster *this,int *scan)

{
  ushort local_38 [6];
  uint local_2c;
  uint local_28;
  uint local_24;
  uint *local_20;
  int local_1c;
  int *local_18;
  Raster *local_14;
  
  local_14 = this;
  for (local_18 = scan; *local_18 != -99999; local_18 = local_18 + 6) {
    local_1c = *(int *)(local_14->aRemainingState + 0x334) - *local_18;
    *(int *)(local_14->aRemainingState + 0x338) =
         *(int *)(local_14->aRemainingState + 0x338) + *(int *)(local_14->aRemainingState + 0x33c);
    if (*(int *)(local_14->aRemainingState + 0x338) < 0) {
      *(int *)(local_14->aRemainingState + 0x334) =
           *(int *)(local_14->aRemainingState + 0x334) + *(int *)(local_14->aRemainingState + 0x344)
      ;
    }
    else {
      *(int *)(local_14->aRemainingState + 0x334) =
           *(int *)(local_14->aRemainingState + 0x334) + *(int *)(local_14->aRemainingState + 0x348)
      ;
      *(int *)(local_14->aRemainingState + 0x338) =
           *(int *)(local_14->aRemainingState + 0x338) - *(int *)(local_14->aRemainingState + 0x340)
      ;
    }
    if (0 < local_1c) {
      local_20 = (uint *)local_18[1];
      local_24 = local_18[2];
      do {
        local_28 = *local_20;
        local_2c = ((local_24 & 0xffffff) >> 8) << 0x10;
        if (local_28 <= local_2c) {
          memcpy(local_38,&local_28,2);
          ScreenBlitter_Blend50Rgb565(local_38,(uint16_t *)(local_14->aRemainingState + 0x3bc));
          *local_20 = local_38[0] | local_2c;
        }
        local_20 = local_20 + 1;
        local_24 = local_24 + *(int *)(local_14->aRemainingState + 0x34c);
        local_1c = local_1c + -1;
      } while (local_1c != 0);
    }
  }
  return;
}


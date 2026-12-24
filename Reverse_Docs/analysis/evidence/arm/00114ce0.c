// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00114ce0
// Existing name: DecodeSauAdpcm
// Exact native signature: void __stdcall DecodeSauAdpcm(AudioData * audioData, uint8_t * compressed, int32_t compressedBytes, int16_t * pcm)
// Body: 0x00114ce0..0x00114ec7
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00114b30", "name": "LoadSauResource"}]
// callees: []
// refs: ["0x00000007<0x0015fa88", "0x00008000", "0x00114d38", "0x00114d6c", "0x00114d78", "0x00114d9c", "0x00114e18", "0x00114e2c", "0x00114e50", "0x00114e84", "0x00114e9c", "0x00114ec0", "0x00114ec8", "0x00114ecc", "0x00157a68", "0x00157a88", "0x0015fa68<0x00114ecc", "0x0015fa88<0x00114ec8", "0xffff8000"]


// VERIFIED P21-A: args are AudioData* (unused), compressed bytes (read-only), compressedBytes,
// output PCM. Eight low-first nibbles per little-endian word; predictor/index start zero, index
// clamps 0..88 and predictor signed16. Unaligned final word may cross the native allocation;
// portable zero-pads only the unread tail without changing consumed bits. Native PCM FNV-1a:
// ui_selectitem 900e2604 (last sample 10), 7DaysPiano03 25cab805.

void DecodeSauAdpcm(AudioData *audioData,uint8_t *compressed,int32_t compressedBytes,int16_t *pcm)

{
  uint uVar1;
  uint uVar2;
  int local_40;
  int16_t *local_3c;
  uint local_38;
  int local_34;
  int local_30;
  int local_2c;
  uint8_t *local_24;
  
  local_2c = 0;
  local_34 = 0;
  local_38 = 0x20;
  local_3c = pcm;
  local_24 = compressed;
  while (local_24 < compressed + compressedBytes) {
    if ((int)local_38 < 0x1c) {
      local_38 = local_38 + 4;
    }
    else {
                    // Native unaligned word load may cross compressed allocation end; portable
                    // copies remaining bytes into a zero word.
      local_40 = *(int *)local_24;
      local_38 = 0;
    }
    if ((local_38 >> 2 & 1) != 0) {
      local_24 = local_24 + 1;
    }
    uVar1 = local_40 >> (local_38 & 0xff);
    uVar2 = uVar1 & 7;
    local_30 = ((int)(uVar2 * *(int *)(PTR_g_anSauAdpcmStepTable_00114ec8 + local_34 * 4)) >> 2) +
               (*(int *)(PTR_g_anSauAdpcmStepTable_00114ec8 + local_34 * 4) >> 3);
    local_34 = local_34 + *(int *)(PTR_g_anSauAdpcmIndexAdjustments_00114ecc + uVar2 * 4);
    if (local_34 < 0) {
      local_34 = 0;
    }
    else if (0x58 < local_34) {
      local_34 = 0x58;
    }
    if ((uVar1 & 0xf) >> 3 != 0) {
      local_30 = -local_30;
    }
    local_2c = local_2c + local_30;
    if (local_2c < 0x8000) {
      if (local_2c < -0x8000) {
        local_2c = -0x8000;
      }
    }
    else {
      local_2c = 0x7fff;
    }
    *local_3c = (int16_t)local_2c;
    local_3c = local_3c + 1;
  }
  return;
}


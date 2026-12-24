// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000d4044
// Existing name: ScreenBlitter_SubtractRgb565
// Exact native signature: void __stdcall ScreenBlitter_SubtractRgb565(uint16_t * destination, uint16_t * source)
// Body: 0x000d4044..0x000d41d7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000d39bc", "name": "ScreenBlitter_FillSubtract"}, {"address": "000d1aec", "name": "ScreenBlitter_ScaledSubtract"}, {"address": "000d2908", "name": "ScreenBlitter_ScaledSubtractKey"}, {"address": "000d0314", "name": "ScreenBlitter_UnscaledSubtract"}, {"address": "000d0e58", "name": "ScreenBlitter_UnscaledSubtractKey"}]
// callees: []
// refs: ["0x0000f800", "0x000d40cc", "0x000d4134", "0x000d419c"]


// Saturating RGB565 subtract mutates destination with destination-source order. BIC-with-mask
// detects negative/wrapped channel results and leaves zero in that channel. Native Unicorn
// differential matches portable per-channel clamp.

void ScreenBlitter_SubtractRgb565(uint16_t *destination,uint16_t *source)

{
  uint uVar1;
  undefined2 local_1a;
  
  local_1a = 0;
  uVar1 = ((byte)*destination & 0x1f) - ((byte)*source & 0x1f);
  if ((uVar1 & 0xffffffe0) == 0) {
    local_1a = (ushort)uVar1;
  }
  uVar1 = (*destination & 0x7e0) - (*source & 0x7e0);
  if ((uVar1 & 0xfffff81f) == 0) {
    local_1a = local_1a | (ushort)uVar1;
  }
  uVar1 = (*(byte *)((int)destination + 1) & 0xf8) * 0x100 +
          (*(byte *)((int)source + 1) & 0xf8) * -0x100;
  if ((uVar1 & 0xffff03ff) == 0) {
    local_1a = local_1a | (ushort)uVar1;
  }
  *(undefined1 *)destination = (undefined1)local_1a;
  *(undefined1 *)((int)destination + 1) = local_1a._1_1_;
  return;
}


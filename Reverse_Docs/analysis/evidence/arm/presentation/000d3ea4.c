// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000d3ea4
// Existing name: ScreenBlitter_AddRgb565
// Exact native signature: void __stdcall ScreenBlitter_AddRgb565(uint16_t * destination, uint16_t * source)
// Body: 0x000d3ea4..0x000d4043
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000d38a4", "name": "ScreenBlitter_FillAdd"}, {"address": "000d1890", "name": "ScreenBlitter_ScaledAdd"}, {"address": "000d2698", "name": "ScreenBlitter_ScaledAddKey"}, {"address": "000d0138", "name": "ScreenBlitter_UnscaledAdd"}, {"address": "000d0c54", "name": "ScreenBlitter_UnscaledAddKey"}]
// callees: []
// refs: ["0x0000f800", "0x000d3f20", "0x000d3f8c", "0x000d3ff8"]


// Saturating RGB565 add mutates destination. Each channel is masked, summed with signed BLE
// saturation to 0x1f/0x7e0/0xf800, then both result bytes are stored. Native Unicorn differential
// and portable formula match over channel/boundary cases.

void ScreenBlitter_AddRgb565(uint16_t *destination,uint16_t *source)

{
  ushort uVar1;
  uint local_20;
  byte local_1a;
  byte bStack_19;
  
  local_1a = ((byte)*destination & 0x1f) + ((byte)*source & 0x1f);
  if (0x1f < local_1a) {
    local_1a = 0x1f;
  }
  local_20._0_2_ = (*destination & 0x7e0) + (*source & 0x7e0);
  if (0x7e0 < (ushort)local_20) {
    local_20._0_2_ = 0x7e0;
  }
  uVar1 = (ushort)local_20;
  local_1a = local_1a | (byte)(ushort)local_20;
  local_20 = (*(byte *)((int)destination + 1) & 0xf8) * 0x100 +
             (*(byte *)((int)source + 1) & 0xf8) * 0x100;
  if (0xf800 < local_20) {
    local_20 = 0xf800;
  }
  bStack_19 = (byte)(uVar1 >> 8) | (byte)(local_20 >> 8);
  *(byte *)destination = local_1a;
  *(byte *)((int)destination + 1) = bStack_19;
  return;
}


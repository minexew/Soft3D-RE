// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000d48f8
// Existing name: ScreenBlitter_Clear
// Exact native signature: void __stdcall ScreenBlitter_Clear(int * this, byte red, byte green, byte blue)
// Body: 0x000d48f8..0x000d49c7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0004f0cc", "name": "MainUIDlg_Update"}, {"address": "000302fc", "name": "Scene_DrawAuthorization"}]
// callees: [{"address": "0001dda4", "name": "PackRgb565"}]
// refs: ["0x0001dda4", "0x000d498c", "0x000d49c0"]


// Clear writes RGB565 with zero high bits from last pixel down through index 1; original loop
// leaves pixel 0 unchanged.

void ScreenBlitter_Clear(int *this,byte red,byte green,byte blue)

{
  int local_28;
  uint *local_24;
  ushort local_20 [4];
  byte local_17;
  byte local_16;
  byte local_15;
  int *local_14;
  
  local_17 = blue;
  local_16 = green;
  local_15 = red;
  local_14 = this;
  PackRgb565((byte *)local_20,red,green,blue);
  local_24 = (uint *)(*local_14 * local_14[1] * 4 + local_14[2]);
  local_28 = *local_14 * local_14[1];
  while (local_24 = local_24 + -1, local_28 = local_28 + -1, local_28 != 0) {
    *local_24 = (uint)local_20[0];
  }
  return;
}


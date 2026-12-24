// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e4824
// Existing name: InkShader_SubtractInk
// Exact native signature: uint __stdcall InkShader_SubtractInk(uint * pixel, ushort * ink)
// Body: 0x000e4824..0x000e4987
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000e3ae4", "name": "InkShader_Render"}]
// callees: []
// refs: ["0x0000f800", "0x000e48c0", "0x000e490c", "0x000e4964"]


// Subtract packed ink RGB from 0x00RRGGBB and clamp each channel at zero. B subtract=(ink&31)*8;
// G=(ink&0x7e0)>>3; R=(ink&0xf800)>>8.

uint InkShader_SubtractInk(uint *pixel,ushort *ink)

{
  uint uVar1;
  uint uVar2;
  uint local_2c;
  
  local_2c = (*pixel & 0xff) + ((byte)*ink & 0x1f) * -8;
  if ((int)local_2c < 0) {
    local_2c = 0;
  }
  uVar2 = local_2c;
  local_2c = ((*pixel & 0xff00) >> 8) - ((int)(*ink & 0x7e0) >> 3);
  if ((int)local_2c < 0) {
    local_2c = 0;
  }
  uVar1 = local_2c << 8;
  local_2c = ((*pixel & 0xff0000) >> 0x10) - ((int)((*(byte *)((int)ink + 1) & 0xf8) << 8) >> 8);
  if ((int)local_2c < 0) {
    local_2c = 0;
  }
  return uVar2 | uVar1 | local_2c << 0x10;
}


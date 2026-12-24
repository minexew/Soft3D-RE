// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e4990
// Existing name: TwistShader_ExpandRgb565
// Exact native signature: void __stdcall TwistShader_ExpandRgb565(uint * destination, ushort pixel)
// Body: 0x000e4990..0x000e49d7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000e43f0", "name": "TwistShader_Render"}]
// callees: []
// refs: ["0x0000f800"]


// Expand RGB565 to 32-bit without bit replication: (pixel&0xf800)<<8 | (pixel&0x07e0)<<5 |
// (pixel&0x001f)<<3.

void TwistShader_ExpandRgb565(uint *destination,ushort pixel)

{
  uint uVar1;
  
  uVar1 = (uint)pixel;
  *destination = (uVar1 & 0xf800) << 8 | (uVar1 & 0x7e0) << 5 | (uVar1 & 0x1f) << 3;
  return;
}


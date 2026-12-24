// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0012a0e4
// Existing name: GetPow2
// Exact native signature: int __stdcall GetPow2(uint value)
// Body: 0x0012a0e4..0x0012a17b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00111a4c", "name": "Bsp_BuildFaceLightmapInfo"}, {"address": "000d818c", "name": "ParseStxTexture"}, {"address": "000d7ff8", "name": "Texture_Resize"}]
// callees: []
// refs: ["0x0012a120", "0x0012a14c", "0x0012a168", "0x0012a170"]


// Exact power-of-two exponent; 1 returns 0 and non-powers return -1. Native inputs above 0x80000000
// do not terminate when the shifting probe wraps; the portable public API returns -1 as a safety
// guard.

int GetPow2(uint value)

{
  int local_20;
  uint local_1c;
  int local_18;
  
  local_18 = 1;
  local_1c = 2;
  if (value == 1) {
    local_20 = 0;
  }
  else {
    for (; local_1c < value; local_1c = local_1c << 1) {
      local_18 = local_18 + 1;
    }
    if (local_1c == value) {
      local_20 = local_18;
    }
    else {
      local_20 = -1;
    }
  }
  return local_20;
}


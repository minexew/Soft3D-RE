// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0012a17c
// Existing name: ConvPow2
// Exact native signature: uint __stdcall ConvPow2(uint value)
// Body: 0x0012a17c..0x0012a1f7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00111a4c", "name": "Bsp_BuildFaceLightmapInfo"}]
// callees: []
// refs: ["0x0012a1bc", "0x0012a1c4", "0x0012a1e4", "0x0012a1ec"]


// Return an existing power of two or the next higher one; zero is returned unchanged. Native inputs
// above 0x80000000 do not terminate; the portable public API returns zero as a safety guard.

uint ConvPow2(uint value)

{
  uint local_1c;
  uint local_18;
  
  if ((~value + 1 & value) == value) {
    local_1c = value;
  }
  else {
    for (local_18 = 2; local_18 < value; local_18 = local_18 << 1) {
    }
    local_1c = local_18;
  }
  return local_1c;
}


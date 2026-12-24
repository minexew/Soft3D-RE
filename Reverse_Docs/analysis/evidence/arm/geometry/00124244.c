// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00124244
// Existing name: FixedSqrt
// Exact native signature: int __stdcall FixedSqrt(int value)
// Body: 0x00124244..0x0012486f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0007fad4", "name": "CameraController_ClipCamera"}, {"address": "0007b608", "name": "CameraController_Reset"}, {"address": "0007cc44", "name": "CameraController_StartPath"}, {"address": "0007dd9c", "name": "CameraController_UpdateOrbitFollow"}, {"address": "0007ec08", "name": "CameraController_UpdatePath"}, {"address": "00061c6c", "name": "FixedSqrtFromPointer"}]
// callees: [{"address": "00010d98", "name": "Fixed_Set"}]
// refs: ["0x00008000", "0x00010000", "0x00010d98", "0x00040000", "0x000f8000", "0x001242b8", "0x001242c4", "0x00124314", "0x00124320", "0x00124370", "0x0012437c", "0x001243cc", "0x001243d8", "0x00124428", "0x00124434", "0x00124484", "0x00124490", "0x001244e0", "0x001244ec", "0x0012453c", "0x00124548", "0x00124598", "0x001245a4", "0x001245f4", "0x00124600", "0x00124650", "0x0012465c", "0x001246ac", "0x001246b8", "0x00124708", "0x00124714", "0x00124764", "0x00124770", "0x001247c0", "0x001247cc", "0x0012481c", "0x00124828", "0x00124844"]


// Native 16.16 square root using sixteen signed trial stages from bit 0x40000000 through 1,
// followed by conditional rounding and LSL 8. Negative inputs return zero; preserve signed
// comparisons and wrapped trial arithmetic.

int FixedSqrt(int value)

{
  int iVar1;
  int local_28;
  int local_24;
  int local_20;
  undefined4 local_1c;
  uint local_18;
  int local_14;
  
  if (value < 0x40000000) {
    local_18 = 0;
    local_24 = value;
  }
  else {
    local_24 = value + -0x40000000;
    local_18 = 0x40000000;
  }
  iVar1 = local_18 + 0x10000000;
  local_18 = (int)local_18 >> 1;
  if (iVar1 <= local_24) {
    local_24 = local_24 - iVar1;
    local_18 = local_18 | 0x10000000;
  }
  iVar1 = local_18 + 0x4000000;
  local_18 = (int)local_18 >> 1;
  if (iVar1 <= local_24) {
    local_24 = local_24 - iVar1;
    local_18 = local_18 | 0x4000000;
  }
  iVar1 = local_18 + 0x1000000;
  local_18 = (int)local_18 >> 1;
  if (iVar1 <= local_24) {
    local_24 = local_24 - iVar1;
    local_18 = local_18 | 0x1000000;
  }
  iVar1 = local_18 + 0x400000;
  local_18 = (int)local_18 >> 1;
  if (iVar1 <= local_24) {
    local_24 = local_24 - iVar1;
    local_18 = local_18 | 0x400000;
  }
  iVar1 = local_18 + 0x100000;
  local_18 = (int)local_18 >> 1;
  if (iVar1 <= local_24) {
    local_24 = local_24 - iVar1;
    local_18 = local_18 | 0x100000;
  }
  iVar1 = local_18 + 0x40000;
  local_18 = (int)local_18 >> 1;
  if (iVar1 <= local_24) {
    local_24 = local_24 - iVar1;
    local_18 = local_18 | 0x40000;
  }
  iVar1 = local_18 + 0x10000;
  local_18 = (int)local_18 >> 1;
  if (iVar1 <= local_24) {
    local_24 = local_24 - iVar1;
    local_18 = local_18 | 0x10000;
  }
  iVar1 = local_18 + 0x4000;
  local_18 = (int)local_18 >> 1;
  if (iVar1 <= local_24) {
    local_24 = local_24 - iVar1;
    local_18 = local_18 | 0x4000;
  }
  iVar1 = local_18 + 0x1000;
  local_18 = (int)local_18 >> 1;
  if (iVar1 <= local_24) {
    local_24 = local_24 - iVar1;
    local_18 = local_18 | 0x1000;
  }
  iVar1 = local_18 + 0x400;
  local_18 = (int)local_18 >> 1;
  if (iVar1 <= local_24) {
    local_24 = local_24 - iVar1;
    local_18 = local_18 | 0x400;
  }
  iVar1 = local_18 + 0x100;
  local_18 = (int)local_18 >> 1;
  if (iVar1 <= local_24) {
    local_24 = local_24 - iVar1;
    local_18 = local_18 | 0x100;
  }
  iVar1 = local_18 + 0x40;
  local_18 = (int)local_18 >> 1;
  if (iVar1 <= local_24) {
    local_24 = local_24 - iVar1;
    local_18 = local_18 | 0x40;
  }
  iVar1 = local_18 + 0x10;
  local_18 = (int)local_18 >> 1;
  if (iVar1 <= local_24) {
    local_24 = local_24 - iVar1;
    local_18 = local_18 | 0x10;
  }
  iVar1 = local_18 + 4;
  local_18 = (int)local_18 >> 1;
  if (iVar1 <= local_24) {
    local_24 = local_24 - iVar1;
    local_18 = local_18 | 4;
  }
  local_1c = 1;
  local_20 = local_18 + 1;
  local_18 = (int)local_18 >> 1;
  if (local_20 <= local_24) {
    local_24 = local_24 - local_20;
    local_18 = local_18 | 1;
  }
  if ((int)local_18 < local_24) {
    local_18 = local_18 + 1;
  }
  local_18 = local_18 << 8;
  local_14 = value;
  Fixed_Set(&local_28,local_18);
  return local_28;
}


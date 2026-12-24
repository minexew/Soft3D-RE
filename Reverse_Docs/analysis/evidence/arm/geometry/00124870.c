// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00124870
// Existing name: FixedInverseSqrt
// Exact native signature: int __stdcall FixedInverseSqrt(int value)
// Body: 0x00124870..0x00124e77
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "001279d0", "name": "FixedInverseSqrtDuplicate"}]
// callees: [{"address": "00010d98", "name": "Fixed_Set"}]
// refs: ["0x00008000", "0x00010000", "0x00010d98", "0x001248fc", "0x00124960", "0x001249c4", "0x00124a28", "0x00124a8c", "0x00124af0", "0x00124b54", "0x00124bb8", "0x00124c1c", "0x00124c80", "0x00124ce4", "0x00124d48", "0x00124dac", "0x00124e10", "0x00124e58"]


// Native inverse-square-root approximation. Fourteen signed trial thresholds use 0x4000
// (equivalently trial < 0x4001), arithmetic shifts, and wrapped additions. Zero and negative inputs
// return 0x1fffc; one returns 0x10000.

int FixedInverseSqrt(int value)

{
  int iVar1;
  int iVar2;
  int local_2c;
  int local_28;
  int local_24;
  int local_18;
  int local_14;
  
  local_24 = 0;
  local_28 = 0;
  local_2c = 0;
  iVar2 = value >> 2;
  if (iVar2 < 0x4001) {
    local_24 = 0x10000;
    local_2c = value >> 1;
    local_28 = iVar2;
  }
  iVar1 = (local_2c >> 1) + local_28 + (value >> 4);
  if (iVar1 < 0x4001) {
    local_24 = local_24 + 0x8000;
    local_2c = local_2c + iVar2;
    local_28 = iVar1;
  }
  iVar2 = (local_2c >> 2) + local_28 + (value >> 6);
  if (iVar2 < 0x4001) {
    local_24 = local_24 + 0x4000;
    local_2c = local_2c + (value >> 3);
    local_28 = iVar2;
  }
  iVar2 = (local_2c >> 3) + local_28 + (value >> 8);
  if (iVar2 < 0x4001) {
    local_24 = local_24 + 0x2000;
    local_2c = local_2c + (value >> 4);
    local_28 = iVar2;
  }
  iVar2 = (local_2c >> 4) + local_28 + (value >> 10);
  if (iVar2 < 0x4001) {
    local_24 = local_24 + 0x1000;
    local_2c = local_2c + (value >> 5);
    local_28 = iVar2;
  }
  iVar2 = (local_2c >> 5) + local_28 + (value >> 0xc);
  if (iVar2 < 0x4001) {
    local_24 = local_24 + 0x800;
    local_2c = local_2c + (value >> 6);
    local_28 = iVar2;
  }
  iVar2 = (local_2c >> 6) + local_28 + (value >> 0xe);
  if (iVar2 < 0x4001) {
    local_24 = local_24 + 0x400;
    local_2c = local_2c + (value >> 7);
    local_28 = iVar2;
  }
  iVar2 = (local_2c >> 7) + local_28 + (value >> 0x10);
  if (iVar2 < 0x4001) {
    local_24 = local_24 + 0x200;
    local_2c = local_2c + (value >> 8);
    local_28 = iVar2;
  }
  iVar2 = (local_2c >> 8) + local_28 + (value >> 0x12);
  if (iVar2 < 0x4001) {
    local_24 = local_24 + 0x100;
    local_2c = local_2c + (value >> 9);
    local_28 = iVar2;
  }
  iVar2 = (local_2c >> 9) + local_28 + (value >> 0x14);
  if (iVar2 < 0x4001) {
    local_24 = local_24 + 0x80;
    local_2c = local_2c + (value >> 10);
    local_28 = iVar2;
  }
  iVar2 = (local_2c >> 10) + local_28 + (value >> 0x16);
  if (iVar2 < 0x4001) {
    local_24 = local_24 + 0x40;
    local_2c = local_2c + (value >> 0xb);
    local_28 = iVar2;
  }
  iVar2 = (local_2c >> 0xb) + local_28 + (value >> 0x18);
  if (iVar2 < 0x4001) {
    local_24 = local_24 + 0x20;
    local_2c = local_2c + (value >> 0xc);
    local_28 = iVar2;
  }
  iVar2 = (local_2c >> 0xc) + local_28 + (value >> 0x1a);
  if (iVar2 < 0x4001) {
    local_24 = local_24 + 0x10;
    local_2c = local_2c + (value >> 0xd);
    local_28 = iVar2;
  }
  iVar2 = (local_2c >> 0xd) + local_28 + (value >> 0x1c);
  if (iVar2 < 0x4001) {
    local_24 = local_24 + 8;
    local_2c = local_2c + (value >> 0xe);
    local_28 = iVar2;
  }
  if ((local_2c >> 0xe) + local_28 + (value >> 0x1e) < 0x4001) {
    local_24 = local_24 + 4;
  }
  local_14 = value;
  Fixed_Set(&local_18,local_24);
  return local_18;
}


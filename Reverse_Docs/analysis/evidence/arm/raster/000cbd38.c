// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000cbd38
// Existing name: Raster_SelectPolygonExtrema
// Exact native signature: undefined __stdcall Raster_SelectPolygonExtrema(int param_1)
// Body: 0x000cbd38..0x000cc24b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000cba40", "name": "Raster_PrepareClippedPolygon"}]
// callees: []
// refs: ["0x000cbe24", "0x000cbea8", "0x000cbeec", "0x000cbf30", "0x000cbf40", "0x000cbfe4", "0x000cc00c", "0x000cc0a0", "0x000cc0cc", "0x000cc160", "0x000cc188", "0x000cc21c", "0x000cc244"]


void Raster_SelectPolygonExtrema(int param_1)

{
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  
  local_18 = 0;
  local_1c = 0;
  local_20 = 0;
  local_24 = 0;
  local_28 = *(int *)(param_1 + 0x6c);
  local_2c = *(int *)(param_1 + 0x6c);
  local_30 = *(int *)(param_1 + 0x50);
  while (local_30 = local_30 + -1, local_30 != 0) {
    if (*(int *)(local_30 * 0x34 + param_1 + 0x6c) < local_28) {
      local_18 = local_30;
      local_1c = local_30;
      local_28 = *(int *)(local_30 * 0x34 + param_1 + 0x6c);
    }
    else if (local_2c < *(int *)(local_30 * 0x34 + param_1 + 0x6c)) {
      local_20 = local_30;
      local_24 = local_30;
      local_2c = *(int *)(local_30 * 0x34 + param_1 + 0x6c);
    }
    else {
      if (*(int *)(local_30 * 0x34 + param_1 + 0x6c) == local_28) {
        local_1c = local_30;
      }
      if (*(int *)(local_30 * 0x34 + param_1 + 0x6c) == local_2c) {
        local_24 = local_30;
      }
    }
  }
  if (*(int *)(param_1 + 500) < 0) {
    if (*(int *)(local_18 * 0x34 + param_1 + 0x68) < *(int *)(local_1c * 0x34 + param_1 + 0x68)) {
      *(int *)(param_1 + 0x1a8c) = local_18;
      *(int *)(param_1 + 0x1a94) = local_1c;
    }
    else {
      *(int *)(param_1 + 0x1a8c) = local_1c;
      *(int *)(param_1 + 0x1a94) = local_18;
    }
    if (*(int *)(local_20 * 0x34 + param_1 + 0x68) < *(int *)(local_24 * 0x34 + param_1 + 0x68)) {
      *(int *)(param_1 + 0x1a90) = local_20;
      *(int *)(param_1 + 0x1a98) = local_24;
    }
    else {
      *(int *)(param_1 + 0x1a90) = local_24;
      *(int *)(param_1 + 0x1a98) = local_20;
    }
  }
  else {
    if (*(int *)(local_18 * 0x34 + param_1 + 0x68) < *(int *)(local_1c * 0x34 + param_1 + 0x68)) {
      *(int *)(param_1 + 0x1a8c) = local_1c;
      *(int *)(param_1 + 0x1a94) = local_18;
    }
    else {
      *(int *)(param_1 + 0x1a8c) = local_18;
      *(int *)(param_1 + 0x1a94) = local_1c;
    }
    if (*(int *)(local_20 * 0x34 + param_1 + 0x68) < *(int *)(local_24 * 0x34 + param_1 + 0x68)) {
      *(int *)(param_1 + 0x1a90) = local_24;
      *(int *)(param_1 + 0x1a98) = local_20;
    }
    else {
      *(int *)(param_1 + 0x1a90) = local_20;
      *(int *)(param_1 + 0x1a98) = local_24;
    }
  }
  return;
}


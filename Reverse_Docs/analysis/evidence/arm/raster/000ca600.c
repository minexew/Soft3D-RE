// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000ca600
// Existing name: Raster_SelectEdgeOrder
// Exact native signature: void __stdcall Raster_SelectEdgeOrder(Raster * this)
// Body: 0x000ca600..0x000ca7ff
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000ca29c", "name": "Raster_PrepareTriangle"}]
// callees: []
// refs: ["0x000ca640", "0x000ca650", "0x000ca6b4", "0x000ca6d0", "0x000ca6d8", "0x000ca718", "0x000ca734", "0x000ca774", "0x000ca790", "0x000ca7b4", "0x000ca7d8", "0x000ca7f8"]


// Selects a specialized edge-table entry from original signed area plus Y-order swaps, including
// flat-top/flat-bottom cases. This is equivalent to choosing span direction from post-sort signed
// area in the portable implementation.

void Raster_SelectEdgeOrder(Raster *this)

{
  void *edgeTable;
  int yOrder;
  
  yOrder = 0;
  if (*(int *)(this->aBase + 500) < 0) {
    edgeTable = this->aRemainingState + 0x10;
  }
  else {
    edgeTable = this->aRemainingState + 400;
  }
  if (*(int *)(this->aBase + 0x24) <= *(int *)(this->aBase + 0xc)) {
    if (*(int *)(this->aBase + 0xc) == *(int *)(this->aBase + 0x24)) {
      if (*(int *)(this->aBase + 0xc) < *(int *)(this->aBase + 0x3c)) {
        *(int *)(this->aRemainingState + 0x310) = (int)edgeTable + 0x40;
        return;
      }
      *(int *)(this->aRemainingState + 0x310) = (int)edgeTable + 0xa0;
      return;
    }
    yOrder = 1;
  }
  if (*(int *)(this->aBase + 0xc) == *(int *)(this->aBase + 0x3c)) {
    if (yOrder == 0) {
      *(int *)(this->aRemainingState + 0x310) = (int)edgeTable + 0x120;
    }
    else {
      *(int *)(this->aRemainingState + 0x310) = (int)edgeTable + 0x100;
    }
  }
  else if (*(int *)(this->aBase + 0x24) == *(int *)(this->aBase + 0x3c)) {
    if (yOrder == 0) {
      *(int *)(this->aRemainingState + 0x310) = (int)edgeTable + 0x160;
    }
    else {
      *(int *)(this->aRemainingState + 0x310) = (int)edgeTable + 0x140;
    }
  }
  else {
    if (*(int *)(this->aBase + 0x3c) < *(int *)(this->aBase + 0xc)) {
      yOrder = yOrder + 2;
    }
    if (*(int *)(this->aBase + 0x3c) < *(int *)(this->aBase + 0x24)) {
      yOrder = yOrder + 4;
    }
    *(void **)(this->aRemainingState + 0x310) = (void *)(yOrder * 0x20 + (int)edgeTable);
  }
  return;
}


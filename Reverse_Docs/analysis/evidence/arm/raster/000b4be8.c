// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000b4be8
// Existing name: Renderer_ComputeVertexLighting
// Exact native signature: void __stdcall Renderer_ComputeVertexLighting(Renderer * this, void * vertex)
// Body: 0x000b4be8..0x000b4cdb
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000b2d54", "name": "Renderer_ClipAndRasterizeTriangle"}]
// callees: []
// refs: ["0x00010000", "0x000b4cb4", "0x000b4cbc", "0x000b4cc4", "0x000b4cd4"]


void Renderer_ComputeVertexLighting(Renderer *this,void *vertex)

{
  longlong lVar1;
  int iVar2;
  uint uVar3;
  
  if ((*(ushort *)vertex & 2) == 0) {
    *(ushort *)vertex = *(ushort *)vertex | 2;
    lVar1 = (longlong)*(int *)(this->aState + 0x1a330) * (longlong)*(int *)((int)vertex + 0x24) +
            (longlong)*(int *)(this->aState + 0x1a32c) * (longlong)*(int *)((int)vertex + 0x20) +
            (longlong)*(int *)((int)vertex + 0x1c) * (longlong)*(int *)(this->aState + 0x1a328);
    lVar1 = (longlong)(int)((uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10) *
            (longlong)*(int *)(this->aState + 0x1a334);
    uVar3 = (uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10;
    iVar2 = *(int *)(this->aState + 0x1a358);
    if (0 < (int)uVar3) {
      iVar2 = iVar2 + uVar3;
    }
    if (iVar2 < *(int *)(this->aState + 0x1a35c)) {
      iVar2 = *(int *)(this->aState + 0x1a35c);
    }
    if (iVar2 < 0x10000) {
      iVar2 = (0x10000 - iVar2) * 0x1f00;
    }
    else {
      iVar2 = 0;
    }
    *(int *)((int)vertex + 0x30) = iVar2;
  }
  return;
}


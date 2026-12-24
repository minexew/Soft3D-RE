// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000cdcb8
// Existing name: Raster_ComputeAttributeDeltas
// Exact native signature: undefined __stdcall Raster_ComputeAttributeDeltas(int param_1)
// Body: 0x000cdcb8..0x000cdf13
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000ca800", "name": "Raster_RasterizeTriangle"}]
// callees: [{"address": "001241fc", "name": "Fixed_GetReciprocalTable"}]
// refs: ["0x000cdcf8", "0x000cdd04", "0x000cdd10", "0x000cdd1c", "0x000cdd28", "0x000cdd48", "0x001241fc"]


void Raster_ComputeAttributeDeltas(int param_1)

{
  int iVar1;
  longlong lVar2;
  undefined *puVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  
  puVar3 = Fixed_GetReciprocalTable();
  uVar4 = *(uint *)(param_1 + 500);
  uVar5 = (uVar4 ^ (int)uVar4 >> 0x1f) - ((int)uVar4 >> 0x1f);
  iVar7 = 0;
  if ((uVar5 & 0xffff0000) == 0) {
    iVar7 = 0x10;
  }
  else {
    if ((uVar5 & 0xff000000) == 0) {
      iVar7 = 8;
      uVar5 = uVar5 * 0x100;
    }
    if ((uVar5 & 0xf0000000) == 0) {
      iVar7 = iVar7 + 4;
      uVar5 = uVar5 << 4;
    }
    if ((uVar5 & 0xc0000000) == 0) {
      iVar7 = iVar7 + 2;
      uVar5 = uVar5 << 2;
    }
    if ((uVar5 & 0x7fffffff) == 0) {
      iVar7 = iVar7 + 1;
      uVar5 = uVar5 << 1;
    }
    uVar5 = uVar5 >> 0x10;
  }
  if ((int)uVar4 < 0) {
    uVar5 = -(*(uint *)(puVar3 + uVar5 * 4) >> (0x12U - iVar7 & 0xff));
  }
  iVar6 = *(int *)(param_1 + 8) - *(int *)(param_1 + 0x38);
  iVar8 = *(int *)(param_1 + 0xc) - *(int *)(param_1 + 0x3c);
  iVar9 = *(int *)(param_1 + 0x20) - *(int *)(param_1 + 0x38);
  iVar10 = *(int *)(param_1 + 0x24) - *(int *)(param_1 + 0x3c);
  iVar7 = *(int *)(param_1 + 0x40) - *(int *)(param_1 + 0x10) >> 6;
  iVar1 = *(int *)(param_1 + 0x28) - *(int *)(param_1 + 0x40) >> 6;
  lVar2 = (longlong)(iVar7 * iVar10 + iVar1 * iVar8) * (longlong)(int)uVar5;
  *(int *)(param_1 + 0x1dd8) =
       (int)((uint)lVar2 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10) >> 6;
  lVar2 = (longlong)-(iVar7 * iVar9 + iVar1 * iVar6) * (longlong)(int)uVar5;
  *(int *)(param_1 + 0x1de8) =
       (int)((uint)lVar2 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10) >> 6;
  iVar7 = *(int *)(param_1 + 0x2c) - *(int *)(param_1 + 0x44) >> 6;
  iVar1 = -(*(int *)(param_1 + 0x14) - *(int *)(param_1 + 0x44) >> 6);
  lVar2 = (longlong)(iVar1 * iVar10 + iVar7 * iVar8) * (longlong)(int)uVar5;
  *(int *)(param_1 + 0x1ddc) =
       (int)((uint)lVar2 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10) >> 6;
  lVar2 = (longlong)-(iVar1 * iVar9 + iVar7 * iVar6) * (longlong)(int)uVar5;
  *(int *)(param_1 + 0x1dec) =
       (int)((uint)lVar2 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10) >> 6;
  iVar7 = *(int *)(param_1 + 0x30) - *(int *)(param_1 + 0x48) >> 6;
  iVar1 = -(*(int *)(param_1 + 0x18) - *(int *)(param_1 + 0x48) >> 6);
  lVar2 = (longlong)(iVar1 * iVar10 + iVar7 * iVar8) * (longlong)(int)uVar5;
  *(int *)(param_1 + 0x1de0) =
       (int)((uint)lVar2 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10) >> 6;
  lVar2 = (longlong)-(iVar1 * iVar9 + iVar7 * iVar6) * (longlong)(int)uVar5;
  *(int *)(param_1 + 0x1df0) =
       (int)((uint)lVar2 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10) >> 6;
  iVar7 = *(int *)(param_1 + 0x4c) - *(int *)(param_1 + 0x1c) >> 4;
  iVar1 = *(int *)(param_1 + 0x34) - *(int *)(param_1 + 0x4c) >> 4;
  lVar2 = (longlong)(iVar7 * iVar10 + iVar1 * iVar8) * (longlong)(int)uVar5;
  *(int *)(param_1 + 0x1de4) =
       (int)((uint)lVar2 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10) >> 8;
  lVar2 = (longlong)-(iVar7 * iVar9 + iVar1 * iVar6) * (longlong)(int)uVar5;
  *(int *)(param_1 + 0x1df4) =
       (int)((uint)lVar2 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10) >> 8;
  return;
}


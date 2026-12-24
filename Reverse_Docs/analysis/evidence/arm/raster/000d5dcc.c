// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000d5dcc
// Existing name: Renderer_ClipBottomEdge
// Exact native signature: undefined __stdcall Renderer_ClipBottomEdge(int param_1, int param_2, int param_3, int param_4)
// Body: 0x000d5dcc..0x000d5f2b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000d6268", "name": "Renderer_ClipPolygonAndRasterize"}]
// callees: [{"address": "001241fc", "name": "Fixed_GetReciprocalTable"}]
// refs: ["0x00008000", "0x000d5e24", "0x000d5e54", "0x001241fc"]


void Renderer_ClipBottomEdge(int param_1,int param_2,int param_3,int param_4)

{
  uint uVar1;
  longlong lVar2;
  undefined *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  
  puVar3 = Fixed_GetReciprocalTable();
  iVar4 = *(int *)(param_2 + 0x18);
  iVar6 = *(int *)(param_3 + 0x18);
  iVar8 = iVar6;
  iVar9 = param_2;
  if (iVar4 < iVar6) {
    iVar8 = iVar4;
    iVar4 = iVar6;
    iVar9 = param_3;
    param_3 = param_2;
  }
  uVar10 = *(int *)(param_1 + 0x14) - iVar4;
  uVar11 = iVar8 - iVar4;
  uVar1 = (int)uVar11 >> 0x1f;
  if ((int)uVar11 < 0) {
    uVar11 = (uVar11 ^ uVar1) - uVar1;
    uVar10 = (uVar10 ^ uVar1) - uVar1;
  }
  iVar6 = (int)((*(int *)(puVar3 + uVar11 * 4) >> 6) * uVar10) >> 8;
  *(int *)(param_4 + 0x14) =
       (iVar6 * (*(int *)(param_3 + 0x14) - *(int *)(iVar9 + 0x14)) + 0x8000 >> 0x10) +
       *(int *)(iVar9 + 0x14);
  iVar5 = *(int *)(iVar9 + 0xc);
  iVar7 = *(int *)(param_3 + 0xc);
  *(int *)(param_4 + 0x18) = (iVar6 * (iVar8 - iVar4) + 0x8000 >> 0x10) + iVar4;
  lVar2 = (longlong)iVar6 * (longlong)(iVar7 - iVar5);
  iVar4 = *(int *)(iVar9 + 0x28);
  iVar8 = *(int *)(param_3 + 0x28);
  *(uint *)(param_4 + 0xc) = ((uint)lVar2 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10) + iVar5
  ;
  lVar2 = (longlong)(iVar8 - iVar4) * (longlong)iVar6;
  iVar8 = *(int *)(iVar9 + 0x2c);
  iVar5 = *(int *)(param_3 + 0x2c);
  *(uint *)(param_4 + 0x28) =
       ((uint)lVar2 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10) + iVar4;
  lVar2 = (longlong)(iVar5 - iVar8) * (longlong)iVar6;
  iVar4 = *(int *)(iVar9 + 0x30);
  iVar9 = *(int *)(param_3 + 0x30);
  *(uint *)(param_4 + 0x2c) =
       ((uint)lVar2 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10) + iVar8;
  lVar2 = (longlong)(iVar9 - iVar4) * (longlong)iVar6;
  *(uint *)(param_4 + 0x30) =
       ((uint)lVar2 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10) + iVar4;
  return;
}


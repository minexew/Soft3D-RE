// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000d5b0c
// Existing name: Renderer_ClipRightEdge
// Exact native signature: undefined __stdcall Renderer_ClipRightEdge(int param_1, int param_2, int param_3, int param_4)
// Body: 0x000d5b0c..0x000d5c6b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000d6268", "name": "Renderer_ClipPolygonAndRasterize"}]
// callees: [{"address": "001241fc", "name": "Fixed_GetReciprocalTable"}]
// refs: ["0x00008000", "0x000d5b64", "0x000d5b94", "0x001241fc"]


void Renderer_ClipRightEdge(int param_1,int param_2,int param_3,int param_4)

{
  uint uVar1;
  int iVar2;
  longlong lVar3;
  undefined *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  
  puVar4 = Fixed_GetReciprocalTable();
  iVar5 = *(int *)(param_2 + 0x18);
  iVar6 = *(int *)(param_3 + 0x18);
  iVar8 = iVar6;
  iVar9 = param_2;
  if (iVar5 < iVar6) {
    iVar8 = iVar5;
    iVar5 = iVar6;
    iVar9 = param_3;
    param_3 = param_2;
  }
  iVar6 = *(int *)(iVar9 + 0x14);
  uVar10 = *(int *)(param_1 + 0xc) - iVar6;
  uVar11 = *(int *)(param_3 + 0x14) - iVar6;
  uVar1 = (int)uVar11 >> 0x1f;
  if ((int)uVar11 < 0) {
    uVar11 = (uVar11 ^ uVar1) - uVar1;
    uVar10 = (uVar10 ^ uVar1) - uVar1;
  }
  iVar2 = (int)((*(int *)(puVar4 + uVar11 * 4) >> 6) * uVar10) >> 8;
  *(int *)(param_4 + 0x14) = (iVar2 * (*(int *)(param_3 + 0x14) - iVar6) + 0x8000 >> 0x10) + iVar6;
  iVar6 = *(int *)(iVar9 + 0xc);
  iVar7 = *(int *)(param_3 + 0xc);
  *(int *)(param_4 + 0x18) = (iVar2 * (iVar8 - iVar5) + 0x8000 >> 0x10) + iVar5;
  lVar3 = (longlong)iVar2 * (longlong)(iVar7 - iVar6);
  iVar5 = *(int *)(iVar9 + 0x28);
  iVar8 = *(int *)(param_3 + 0x28);
  *(uint *)(param_4 + 0xc) = ((uint)lVar3 >> 0x10 | (int)((ulonglong)lVar3 >> 0x20) << 0x10) + iVar6
  ;
  lVar3 = (longlong)(iVar8 - iVar5) * (longlong)iVar2;
  iVar8 = *(int *)(iVar9 + 0x2c);
  iVar6 = *(int *)(param_3 + 0x2c);
  *(uint *)(param_4 + 0x28) =
       ((uint)lVar3 >> 0x10 | (int)((ulonglong)lVar3 >> 0x20) << 0x10) + iVar5;
  lVar3 = (longlong)(iVar6 - iVar8) * (longlong)iVar2;
  iVar5 = *(int *)(iVar9 + 0x30);
  iVar9 = *(int *)(param_3 + 0x30);
  *(uint *)(param_4 + 0x2c) =
       ((uint)lVar3 >> 0x10 | (int)((ulonglong)lVar3 >> 0x20) << 0x10) + iVar8;
  lVar3 = (longlong)(iVar9 - iVar5) * (longlong)iVar2;
  *(uint *)(param_4 + 0x30) =
       ((uint)lVar3 >> 0x10 | (int)((ulonglong)lVar3 >> 0x20) << 0x10) + iVar5;
  return;
}


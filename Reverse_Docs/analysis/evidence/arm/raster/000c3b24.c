// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000c3b24
// Existing name: Raster_InnerLoop80_TestWriteTextureCopy
// Exact native signature: undefined __stdcall Raster_InnerLoop80_TestWriteTextureCopy(int param_1, int * param_2)
// Body: 0x000c3b24..0x000c3c8b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000c82e8", "name": "GetTexturePalette"}, {"address": "00071a5c", "name": "GetTexturePixels"}]
// refs: ["0x00071a5c", "0x000c3b8c", "0x000c3bb8", "0x000c3c54", "0x000c3c78", "0x000c3c7c", "0x000c3c84", "0x000c82e8"]


void Raster_InnerLoop80_TestWriteTextureCopy(int param_1,int *param_2)

{
  void *pvVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint *puVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  
  pvVar1 = GetTexturePixels(*(void **)(param_1 + 0x1a6c));
  iVar2 = GetTexturePalette(*(int *)(param_1 + 0x1a6c));
  iVar6 = *param_2;
  while (iVar6 != -99999) {
    iVar4 = *(int *)(param_1 + 0x1dc0);
    iVar6 = iVar4 - iVar6;
    iVar8 = *(int *)(param_1 + 0x1dc4) + *(int *)(param_1 + 0x1dc8);
    if (iVar8 < 0 == SCARRY4(*(int *)(param_1 + 0x1dc4),*(int *)(param_1 + 0x1dc8))) {
      *(int *)(param_1 + 0x1dc0) = iVar4 + *(int *)(param_1 + 0x1dd4);
      *(int *)(param_1 + 0x1dc4) = iVar8 - *(int *)(param_1 + 0x1dcc);
    }
    else {
      *(int *)(param_1 + 0x1dc0) = iVar4 + *(int *)(param_1 + 0x1dd0);
      *(int *)(param_1 + 0x1dc4) = iVar8;
    }
    if (0 < iVar6) {
      puVar5 = (uint *)param_2[1];
      uVar9 = param_2[2];
      uVar10 = param_2[3];
      uVar11 = param_2[4];
      if (0 < iVar6) {
        uVar7 = *puVar5;
        while( true ) {
          uVar3 = (uVar9 & 0xffff00) * 0x100;
          if ((int)uVar7 <= (int)uVar3) {
            *puVar5 = uVar3 | *(ushort *)
                               (iVar2 + ((uint)*(byte *)((int)pvVar1 +
                                                        ((*(uint *)(param_1 + 0x1db4) & uVar10) +
                                                         ((uVar11 & *(uint *)(param_1 + 0x1db8)) <<
                                                         (*(uint *)(param_1 + 0x1dbc) & 0xff)) >>
                                                        0x10)) << 5 | 0xf) * 2);
          }
          puVar5 = puVar5 + 1;
          uVar9 = uVar9 + *(int *)(param_1 + 0x1dd8);
          uVar10 = uVar10 + *(int *)(param_1 + 0x1ddc);
          uVar11 = uVar11 + *(int *)(param_1 + 0x1de0);
          if (iVar6 + -1 == 0 || iVar6 < 1) break;
          uVar7 = *puVar5;
          iVar6 = iVar6 + -1;
        }
      }
    }
    param_2 = param_2 + 6;
    iVar6 = *param_2;
  }
  return;
}


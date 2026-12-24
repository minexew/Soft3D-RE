// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000af3e4
// Existing name: FogShader_Render
// Exact native signature: void __stdcall FogShader_Render(FogShader * this, ushort * source, uint * destination)
// Body: 0x000af3e4..0x000af657
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: []
// refs: ["0x0000f000", "0x0000f800", "0x000af4a4", "0x000af4a8", "0x000af4f4", "0x000af4fc", "0x000af538", "0x000af5c0", "0x000af5c4", "0x000af610", "0x000af618", "0x0013af70<0x0000f000"]


void FogShader_Render(FogShader *this,ushort *source,uint *destination)

{
  bool bVar1;
  ushort *puVar2;
  int iVar3;
  int iVar4;
  uint *puVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uchar *puVar10;
  ushort *puVar11;
  uint uVar12;
  uint uVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  
  if ((this->base).nEnabled == 1) {
    puVar5 = (uint *)((this->base).nHeight * ((this->base).nWidth * 4 + -4) + (int)destination);
    iVar3 = (this->base).nHeight;
    iVar6 = (this->base).nWidth;
    puVar10 = this->pAttenuation;
    puVar11 = this->pColors;
    iVar14 = this->nFullFogDepth;
    iVar15 = this->nFogStartDepth;
    iVar16 = (this->base).nWidth;
    iVar7 = (this->base).nHeight;
    iVar9 = iVar7;
    do {
      iVar8 = iVar16;
      do {
        puVar2 = source + 1;
        uVar12 = (uint)*source;
        source = source + 2;
        uVar13 = (uint)*puVar2;
        if ((uVar13 != 0) && ((int)uVar13 < iVar14)) {
          if (iVar15 < (int)uVar13) {
            uVar12 = (uint)*(ushort *)
                            ((int)puVar11 +
                            ((uint)puVar10[uVar13 - iVar15] << 0xd | uVar12 & 0x1e |
                             (uVar12 & 0x780) >> 2 | (uVar12 & 0xf000) >> 3));
          }
          else {
            uVar12 = (uint)this->wGreen;
          }
        }
        *puVar5 = (uVar12 & 0xf800) << 8 | (uVar12 & 0x7e0) << 5 | (uVar12 & 0x1f) << 3;
        puVar5 = puVar5 + -iVar7;
        iVar4 = iVar8 + -1;
        bVar1 = 0 < iVar8;
        iVar8 = iVar4;
      } while (iVar4 != 0 && bVar1);
      puVar5 = puVar5 + iVar3 * iVar6 + 1;
      iVar8 = iVar9 + -1;
      bVar1 = 0 < iVar9;
      iVar9 = iVar8;
    } while (iVar8 != 0 && bVar1);
  }
  else {
    puVar5 = destination + (this->base).nHeight + -1;
    iVar3 = (this->base).nHeight;
    iVar6 = (this->base).nWidth;
    puVar10 = this->pAttenuation;
    puVar11 = this->pColors;
    iVar14 = this->nFullFogDepth;
    iVar15 = this->nFogStartDepth;
    iVar16 = (this->base).nWidth;
    iVar7 = (this->base).nHeight;
    iVar9 = iVar7;
    do {
      iVar8 = iVar16;
      do {
        puVar2 = source + 1;
        uVar12 = (uint)*source;
        source = source + 2;
        uVar13 = (uint)*puVar2;
        if ((uVar13 != 0) && ((int)uVar13 < iVar14)) {
          if (iVar15 < (int)uVar13) {
            uVar12 = (uint)*(ushort *)
                            ((int)puVar11 +
                            ((uint)puVar10[uVar13 - iVar15] << 0xd | uVar12 & 0x1e |
                             (uVar12 & 0x780) >> 2 | (uVar12 & 0xf000) >> 3));
          }
          else {
            uVar12 = (uint)this->wGreen;
          }
        }
        *puVar5 = (uVar12 & 0xf800) << 8 | (uVar12 & 0x7e0) << 5 | (uVar12 & 0x1f) << 3;
        puVar5 = puVar5 + iVar7;
        iVar4 = iVar8 + -1;
        bVar1 = 0 < iVar8;
        iVar8 = iVar4;
      } while (iVar4 != 0 && bVar1);
      puVar5 = puVar5 + -(iVar3 * iVar6 + 1);
      iVar8 = iVar9 + -1;
      bVar1 = 0 < iVar9;
      iVar9 = iVar8;
    } while (iVar8 != 0 && bVar1);
  }
  return;
}


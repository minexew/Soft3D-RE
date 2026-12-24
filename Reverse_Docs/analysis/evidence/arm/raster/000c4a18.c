// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000c4a18
// Existing name: Raster_InnerLoop85_TestWriteLitTextureCopy
// Exact native signature: void __stdcall Raster_InnerLoop85_TestWriteLitTextureCopy(Raster * this, int * scan)
// Body: 0x000c4a18..0x000c4b8f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000c82e8", "name": "GetTexturePalette"}, {"address": "00071a5c", "name": "GetTexturePixels"}]
// refs: ["0x00071a5c", "0x000c4a80", "0x000c4aac", "0x000c4b30", "0x000c4b50", "0x000c4b7c", "0x000c4b80", "0x000c4b88", "0x000c82e8"]


// Optimized selector 85: test+write lit texture copy. Depth comparison is signed (BGT skips),
// unlike the generic unsigned loops. At 0xc4b28-0xc4b30 both the intensity shift and palette OR are
// MOVGT/ORRGT. Intensity<=0 therefore leaves r6 equal to the serialized texel byte and uses that
// byte as the halfword palette index. Intensity>0 uses (index<<5)|(intensity>>8). Preserve this
// native quirk.

void Raster_InnerLoop85_TestWriteLitTextureCopy(Raster *this,int *scan)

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
  uint uVar12;
  
  pvVar1 = GetTexturePixels(this->pTexture);
  iVar2 = GetTexturePalette((int)this->pTexture);
  iVar6 = *scan;
  while (iVar6 != -99999) {
    iVar4 = *(int *)(this->aRemainingState + 0x334);
    iVar6 = iVar4 - iVar6;
    iVar8 = *(int *)(this->aRemainingState + 0x338) + *(int *)(this->aRemainingState + 0x33c);
    if (iVar8 < 0 ==
        SCARRY4(*(int *)(this->aRemainingState + 0x338),*(int *)(this->aRemainingState + 0x33c))) {
      *(int *)(this->aRemainingState + 0x334) = iVar4 + *(int *)(this->aRemainingState + 0x348);
      *(int *)(this->aRemainingState + 0x338) = iVar8 - *(int *)(this->aRemainingState + 0x340);
    }
    else {
      *(int *)(this->aRemainingState + 0x334) = iVar4 + *(int *)(this->aRemainingState + 0x344);
      *(int *)(this->aRemainingState + 0x338) = iVar8;
    }
    if (0 < iVar6) {
      puVar5 = (uint *)scan[1];
      uVar9 = scan[2];
      uVar10 = scan[3];
      uVar11 = scan[4];
      uVar12 = scan[5];
      if (0 < iVar6) {
        uVar7 = *puVar5;
        while( true ) {
          uVar3 = (uVar9 & 0xffff00) * 0x100;
          if ((int)uVar7 <= (int)uVar3) {
            uVar7 = (uint)*(byte *)((int)pvVar1 +
                                   ((*(uint *)(this->aRemainingState + 0x328) & uVar10) +
                                    ((uVar11 & *(uint *)(this->aRemainingState + 0x32c)) <<
                                    (*(uint *)(this->aRemainingState + 0x330) & 0xff)) >> 0x10));
            if (0 < (int)uVar12) {
              uVar7 = uVar12 >> 8 | uVar7 << 5;
            }
            *puVar5 = uVar3 | *(ushort *)(iVar2 + uVar7 * 2);
          }
          puVar5 = puVar5 + 1;
          uVar9 = uVar9 + *(int *)(this->aRemainingState + 0x34c);
          uVar10 = uVar10 + *(int *)(this->aRemainingState + 0x350);
          uVar11 = uVar11 + *(int *)(this->aRemainingState + 0x354);
          uVar12 = uVar12 + *(int *)(this->aRemainingState + 0x358);
          if (iVar6 + -1 == 0 || iVar6 < 1) break;
          uVar7 = *puVar5;
          iVar6 = iVar6 + -1;
        }
      }
    }
    scan = scan + 6;
    iVar6 = *scan;
  }
  return;
}


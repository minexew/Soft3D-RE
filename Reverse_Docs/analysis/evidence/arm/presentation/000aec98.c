// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000aec98
// Existing name: BasicShader_Render
// Exact native signature: void __stdcall BasicShader_Render(BasicShader * this_, void * source, uint32_t * destination)
// Body: 0x000aec98..0x000aeee3
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: []
// refs: ["0x0000f800", "0x000aed2c", "0x000aed30", "0x000aedd8", "0x000aee34", "0x000aee38"]


// Verified RGB565 presentation and both orientations.
// Reads one low 16-bit RGB565 word per 4-byte source pixel, expands without low-bit replication,
// and writes XRGB. enabled==1 starts at destination height*(width-1) and steps -height; other
// values start at height-1 and step +height. Inner bodies are unrolled by four and native frame
// width 320 is divisible by four. Native execution matched portable output for both modes over all
// 65,536 colors and a randomized 320x240 frame.

void BasicShader_Render(BasicShader *this_,void *source,uint32_t *destination)

{
  bool bVar1;
  ushort *puVar2;
  int iVar3;
  int iVar4;
  uint32_t *puVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  
  if (this_->nEnabled == 1) {
    puVar5 = (uint32_t *)(this_->nHeight * (this_->nWidth * 4 + -4) + (int)destination);
    iVar3 = this_->nHeight;
    iVar6 = this_->nWidth;
    iVar11 = this_->nWidth;
    iVar7 = this_->nHeight;
    iVar9 = iVar7;
    do {
      iVar8 = iVar11;
      do {
        uVar10 = (uint)*(ushort *)source;
        *puVar5 = (uVar10 & 0xf800) << 8 | (uVar10 & 0x7e0) << 5 | (uVar10 & 0x1f) << 3;
        puVar5 = puVar5 + -iVar7;
        uVar10 = (uint)*(ushort *)((int)source + 4);
        *puVar5 = (uVar10 & 0xf800) << 8 | (uVar10 & 0x7e0) << 5 | (uVar10 & 0x1f) << 3;
        puVar5 = puVar5 + -iVar7;
        puVar2 = (ushort *)((int)source + 0xc);
        uVar10 = (uint)*(ushort *)((int)source + 8);
        *puVar5 = (uVar10 & 0xf800) << 8 | (uVar10 & 0x7e0) << 5 | (uVar10 & 0x1f) << 3;
        source = (void *)((int)source + 0x10);
        uVar10 = (uint)*puVar2;
        puVar5[-iVar7] = (uVar10 & 0xf800) << 8 | (uVar10 & 0x7e0) << 5 | (uVar10 & 0x1f) << 3;
        puVar5 = puVar5 + -iVar7 + -iVar7;
        iVar4 = iVar8 + -4;
        bVar1 = 3 < iVar8;
        iVar8 = iVar4;
      } while (iVar4 != 0 && bVar1);
      puVar5 = puVar5 + iVar3 * iVar6 + 1;
      iVar8 = iVar9 + -1;
      bVar1 = 0 < iVar9;
      iVar9 = iVar8;
    } while (iVar8 != 0 && bVar1);
  }
  else {
    puVar5 = destination + this_->nHeight + -1;
    iVar3 = this_->nHeight;
    iVar6 = this_->nWidth;
    iVar11 = this_->nWidth;
    iVar7 = this_->nHeight;
    iVar9 = iVar7;
    do {
      iVar8 = iVar11;
      do {
        uVar10 = (uint)*(ushort *)source;
        *puVar5 = (uVar10 & 0xf800) << 8 | (uVar10 & 0x7e0) << 5 | (uVar10 & 0x1f) << 3;
        puVar5 = puVar5 + iVar7;
        uVar10 = (uint)*(ushort *)((int)source + 4);
        *puVar5 = (uVar10 & 0xf800) << 8 | (uVar10 & 0x7e0) << 5 | (uVar10 & 0x1f) << 3;
        puVar5 = puVar5 + iVar7;
        puVar2 = (ushort *)((int)source + 0xc);
        uVar10 = (uint)*(ushort *)((int)source + 8);
        *puVar5 = (uVar10 & 0xf800) << 8 | (uVar10 & 0x7e0) << 5 | (uVar10 & 0x1f) << 3;
        source = (void *)((int)source + 0x10);
        uVar10 = (uint)*puVar2;
        puVar5[iVar7] = (uVar10 & 0xf800) << 8 | (uVar10 & 0x7e0) << 5 | (uVar10 & 0x1f) << 3;
        puVar5 = puVar5 + iVar7 + iVar7;
        iVar4 = iVar8 + -4;
        bVar1 = 3 < iVar8;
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


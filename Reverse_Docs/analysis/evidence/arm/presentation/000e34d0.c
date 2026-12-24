// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e34d0
// Existing name: FadeShader_Render
// Exact native signature: void __stdcall FadeShader_Render(FadeShader * this, void * source, uint * destination)
// Body: 0x000e34d0..0x000e382f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000e347c", "name": "FadeShader_Complete"}, {"address": "00139ffc", "name": "__aeabi_idivmod"}]
// refs: ["0x0000f800", "0x000e347c", "0x000e3500", "0x000e3544", "0x000e3554", "0x000e3568", "0x000e35a8", "0x000e3644", "0x000e364c", "0x000e36bc", "0x000e36d8", "0x000e36f8", "0x000e3778", "0x000e3780", "0x000e37f0", "0x000e380c", "0x00139ffc"]


// Fade: advance frame before drawing; alpha=frame*31/frameCount, or 32-alpha when fadeOut==0.
// Packed interpolation wraps as uint32. Only depth 0x6fff bypasses. Completion occurs on the call
// after reaching frameCount. The division still calls imported __aeabi_idivmod through 0x139ffc
// when frameCount is zero; Symbian divide-by-zero behavior is UNVERIFIED.

void FadeShader_Render(FadeShader *this,void *source,uint *destination)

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
  uint uVar10;
  uint uVar11;
  int iVar12;
  uint alpha;
  
  if (this->nActive != 0) {
    if (this->nActive != 0) {
      if (this->nFrame == this->nFrameCount) {
        if (this->nMode == 0) {
          this->nCompleted = 1;
        }
        else {
          FadeShader_Complete(this);
        }
      }
      else {
        this->nFrame = this->nFrame + 1;
      }
    }
                    // Call imported __aeabi_idivmod with frame*31 and frameCount. No zero-divisor
                    // guard exists in this body; do not infer the native zero-count result from
                    // host C++.
    alpha = __aeabi_idivmod(this->nFrame * 0x1f,this->nFrameCount);
    if (this->nFadeOut == 0) {
      alpha = 0x20 - alpha;
    }
    if ((this->base).nEnabled == 1) {
      puVar5 = (uint *)((this->base).nHeight * ((this->base).nWidth * 4 + -4) + (int)destination);
      iVar3 = (this->base).nHeight;
      iVar6 = (this->base).nWidth;
      iVar12 = (this->base).nWidth;
      iVar7 = (this->base).nHeight;
      uVar11 = (uint)this->wColor;
      iVar9 = iVar7;
      do {
        iVar8 = iVar12;
        do {
          puVar2 = (ushort *)((int)source + 2);
          uVar10 = (uint)*(ushort *)source;
          source = (void *)((int)source + 4);
          if (*puVar2 == 0x6fff) {
            *puVar5 = (uVar10 & 0xf800) << 8 | (uVar10 & 0x7e0) << 5 | (uVar10 & 0x1f) << 3;
          }
          else {
            uVar10 = (uVar10 & 0xf800) << 10 | (uVar10 & 0x7e0) << 5 | uVar10 & 0x1f;
            uVar10 = (((uVar11 & 0xf800) << 10 | (uVar11 & 0x7e0) << 5 | uVar11 & 0x1f) - uVar10) *
                     (alpha & 0xff) + uVar10 * 0x20;
            *puVar5 = (uVar10 & 0x7c000000) >> 7 | (uVar10 & 0x1f8000) >> 5 | (uVar10 & 0x3e0) >> 2;
          }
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
      iVar12 = (this->base).nWidth;
      iVar7 = (this->base).nHeight;
      uVar11 = (uint)this->wColor;
      iVar9 = iVar7;
      do {
        iVar8 = iVar12;
        do {
          puVar2 = (ushort *)((int)source + 2);
          uVar10 = (uint)*(ushort *)source;
          source = (void *)((int)source + 4);
          if (*puVar2 == 0x6fff) {
            *puVar5 = (uVar10 & 0xf800) << 8 | (uVar10 & 0x7e0) << 5 | (uVar10 & 0x1f) << 3;
          }
          else {
            uVar10 = (uVar10 & 0xf800) << 10 | (uVar10 & 0x7e0) << 5 | uVar10 & 0x1f;
            uVar10 = (((uVar11 & 0xf800) << 10 | (uVar11 & 0x7e0) << 5 | uVar11 & 0x1f) - uVar10) *
                     (alpha & 0xff) + uVar10 * 0x20;
            *puVar5 = (uVar10 & 0x7c000000) >> 7 | (uVar10 & 0x1f8000) >> 5 | (uVar10 & 0x3e0) >> 2;
          }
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
  }
  return;
}


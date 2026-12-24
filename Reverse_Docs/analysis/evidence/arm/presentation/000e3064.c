// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e3064
// Existing name: GrayShader_Render
// Exact native signature: void __stdcall GrayShader_Render(GrayShader * shader, void * source, uint * destination)
// Body: 0x000e3064..0x000e326f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: []
// refs: ["0x0000f800", "0x000e3110", "0x000e3118", "0x000e3148", "0x000e3164", "0x000e3184", "0x000e31f8", "0x000e3200", "0x000e3230", "0x000e324c"]


// Gray presentation. Depth 0x6fff or 0x7fff copies expanded RGB565; other pixels replicate blue as
// (b<<19)|(b<<11)|(b<<3).

void GrayShader_Render(GrayShader *shader,void *source,uint *destination)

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
  int iVar11;
  
  if ((shader->base).nEnabled == 1) {
    puVar5 = (uint *)((shader->base).nHeight * ((shader->base).nWidth * 4 + -4) + (int)destination);
    iVar3 = (shader->base).nHeight;
    iVar6 = (shader->base).nWidth;
    iVar11 = (shader->base).nWidth;
    iVar7 = (shader->base).nHeight;
    iVar9 = iVar7;
    do {
      iVar8 = iVar11;
      do {
        puVar2 = (ushort *)((int)source + 2);
        uVar10 = (uint)*(ushort *)source;
        source = (void *)((int)source + 4);
        if ((*puVar2 == 0x6fff) || (*puVar2 == 0x7fff)) {
          *puVar5 = (uVar10 & 0xf800) << 8 | (uVar10 & 0x7e0) << 5 | (uVar10 & 0x1f) << 3;
        }
        else {
          uVar10 = uVar10 & 0x1f;
          *puVar5 = uVar10 << 0xb | uVar10 << 0x13 | uVar10 << 3;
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
    puVar5 = destination + (shader->base).nHeight + -1;
    iVar3 = (shader->base).nHeight;
    iVar6 = (shader->base).nWidth;
    iVar11 = (shader->base).nWidth;
    iVar7 = (shader->base).nHeight;
    iVar9 = iVar7;
    do {
      iVar8 = iVar11;
      do {
        puVar2 = (ushort *)((int)source + 2);
        uVar10 = (uint)*(ushort *)source;
        source = (void *)((int)source + 4);
        if ((*puVar2 == 0x6fff) || (*puVar2 == 0x7fff)) {
          *puVar5 = (uVar10 & 0xf800) << 8 | (uVar10 & 0x7e0) << 5 | (uVar10 & 0x1f) << 3;
        }
        else {
          uVar10 = uVar10 & 0x1f;
          *puVar5 = uVar10 << 0xb | uVar10 << 0x13 | uVar10 << 3;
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
  return;
}


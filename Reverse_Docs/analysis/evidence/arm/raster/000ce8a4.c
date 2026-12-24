// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000ce8a4
// Existing name: Texture_PrepareClippedDraw
// Exact native signature: undefined __stdcall Texture_PrepareClippedDraw(int param_1)
// Body: 0x000ce8a4..0x000cec47
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "00071a5c", "name": "GetTexturePixels"}]
// refs: ["0x00071a5c", "0x000ce940", "0x000ce98c", "0x000ce9ac", "0x000ce9e4", "0x000cea30", "0x000cea50", "0x000ceae4", "0x000cec40"]


void Texture_PrepareClippedDraw(int param_1)

{
  void *pvVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  if ((((*(int *)(param_1 + 0x208) < *(int *)(param_1 + 0x220)) && (0 < *(int *)(param_1 + 0x210)))
      && (*(int *)(param_1 + 0x20c) < *(int *)(param_1 + 0x224))) && (0 < *(int *)(param_1 + 0x214))
     ) {
    if (*(int *)(param_1 + 0x208) < 0) {
      *(int *)(param_1 + 0x1f8) = *(int *)(param_1 + 0x1f8) - *(int *)(param_1 + 0x208);
      *(undefined4 *)(param_1 + 0x208) = 0;
    }
    iVar2 = *(int *)(param_1 + 0x210) - *(int *)(param_1 + 0x220);
    if (0 < iVar2) {
      *(int *)(param_1 + 0x200) = *(int *)(param_1 + 0x200) - iVar2;
      *(undefined4 *)(param_1 + 0x210) = *(undefined4 *)(param_1 + 0x220);
    }
    if (0 < *(int *)(param_1 + 0x210) - *(int *)(param_1 + 0x208)) {
      if (*(int *)(param_1 + 0x20c) < 0) {
        *(int *)(param_1 + 0x1fc) = *(int *)(param_1 + 0x1fc) - *(int *)(param_1 + 0x20c);
        *(undefined4 *)(param_1 + 0x20c) = 0;
      }
      iVar2 = *(int *)(param_1 + 0x214) - *(int *)(param_1 + 0x224);
      if (0 < iVar2) {
        *(int *)(param_1 + 0x204) = *(int *)(param_1 + 0x204) - iVar2;
        *(undefined4 *)(param_1 + 0x214) = *(undefined4 *)(param_1 + 0x224);
      }
      if (0 < *(int *)(param_1 + 0x214) - *(int *)(param_1 + 0x20c)) {
        iVar2 = *(int *)(param_1 + 0x220) * *(int *)(param_1 + 0x1fc) + *(int *)(param_1 + 0x1f8);
        pvVar1 = GetTexturePixels(*(void **)(param_1 + 0x1a6c));
        *(int *)(param_1 + 0x1da0) = (int)pvVar1 + iVar2;
        if (*(int *)(param_1 + 0x1a78) != 0) {
          pvVar1 = GetTexturePixels(*(void **)(param_1 + 0x1a78));
          *(int *)(param_1 + 0x1da4) = (int)pvVar1 + iVar2;
        }
        iVar2 = *(int *)(param_1 + 0x20c);
        iVar3 = *(int *)(param_1 + 0x220);
        iVar4 = *(int *)(param_1 + 0x208);
        pvVar1 = GetTexturePixels(*(void **)(param_1 + 0x1a68));
        *(void **)(param_1 + 0x1da8) = (void *)((iVar3 * iVar2 + iVar4) * 4 + (int)pvVar1);
      }
    }
  }
  return;
}


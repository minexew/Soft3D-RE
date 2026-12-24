// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000cff90
// Existing name: ScreenBlitter_UnscaledCopy
// Exact native signature: void __stdcall ScreenBlitter_UnscaledCopy(void * this)
// Body: 0x000cff90..0x000d0137
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000d4568", "name": "ScreenBlitter_Ctor"}, {"address": "000d41d8", "name": "ScreenBlitter_CtorDuplicate"}]
// callees: [{"address": "00031f10", "name": "GetTextureWidth"}, {"address": "000d3e1c", "name": "ScreenBlitter_GetPaletteColor"}]
// refs: ["0x00031f10", "0x000cfff8", "0x000d000c", "0x000d00dc", "0x000d0130", "0x000d3e1c"]


void ScreenBlitter_UnscaledCopy(void *this)

{
  byte bVar1;
  uint16_t uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int local_34;
  int local_30;
  byte *local_2c;
  
  iVar4 = *(int *)((int)this + 0x34);
  iVar5 = *(int *)((int)this + 0x2c);
  local_30 = *(int *)((int)this + 0x38);
  iVar6 = *(int *)((int)this + 0x30);
  iVar3 = GetTextureWidth(*(void **)((int)this + 0x10));
  local_2c = *(byte **)((int)this + 0x28);
  for (local_30 = local_30 - iVar6; local_30 != 0; local_30 = local_30 + -1) {
    for (local_34 = 0; local_34 != iVar4 - iVar5; local_34 = local_34 + 1) {
      iVar6 = *(int *)((int)this + 0x20);
      bVar1 = *local_2c;
      local_2c = local_2c + 1;
      uVar2 = ScreenBlitter_GetPaletteColor(*(Texture **)((int)this + 0x10),(uint)bVar1);
      *(uint *)(local_34 * 4 + iVar6) =
           *(uint *)((int)this + 0x58) |
           ((uint)(int)(short)uVar2 >> 8 & 0xff) << 8 | (int)(short)uVar2 & 0xffU;
    }
    *(int *)((int)this + 0x20) = *(int *)((int)this + 0x20) + *(int *)this * 4;
    *(int *)((int)this + 0x28) = *(int *)((int)this + 0x28) + iVar3;
    local_2c = *(byte **)((int)this + 0x28);
  }
  return;
}


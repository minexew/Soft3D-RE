// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000d53c0
// Existing name: ScreenBlitter_SelectMode
// Exact native signature: void __stdcall ScreenBlitter_SelectMode(void * this, uint8_t scaled)
// Body: 0x000d53c0..0x000d5503
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000d4cb0", "name": "ScreenBlitter_BlitScaled"}, {"address": "000d49c8", "name": "ScreenBlitter_BlitUnscaled"}]
// callees: []
// refs: ["0x000d5440", "0x000d545c", "0x000d54b4", "0x000d54fc"]


// SelectMode caches a function descriptor and count. Source transparency byte +0x18 selects
// mode+6*flag within six opaque/key pairs; scaled chooses the scaled table; nonnull secondary +0x14
// selects the dedicated scaled/unscaled secondary entry. Portable
// HasTransparentColor/ValidSecondary paths match this dispatch.

void ScreenBlitter_SelectMode(void *this,uint8_t scaled)

{
  undefined4 uVar1;
  int iVar2;
  uint hasTransparentColor;
  
  hasTransparentColor = (uint)(*(char *)((int)this + 0x18) != '\0');
  if (*(int *)((int)this + 0x14) == 0) {
    if (scaled == 0) {
      iVar2 = hasTransparentColor * 6 + *(int *)((int)this + 0x1c);
      uVar1 = *(undefined4 *)((int)this + iVar2 * 8 + 0x60);
      *(undefined4 *)((int)this + 300) = *(undefined4 *)((int)this + iVar2 * 8 + 0x5c);
      *(undefined4 *)((int)this + 0x130) = uVar1;
    }
    else {
      iVar2 = hasTransparentColor * 6 + *(int *)((int)this + 0x1c);
      uVar1 = *(undefined4 *)((int)this + iVar2 * 8 + 0xc0);
      *(undefined4 *)((int)this + 300) = *(undefined4 *)((int)this + iVar2 * 8 + 0xbc);
      *(undefined4 *)((int)this + 0x130) = uVar1;
    }
  }
  else if (scaled == 0) {
    *(undefined4 *)((int)this + 300) = *(undefined4 *)((int)this + 0x11c);
    *(undefined4 *)((int)this + 0x130) = *(undefined4 *)((int)this + 0x120);
  }
  else {
    *(undefined4 *)((int)this + 300) = *(undefined4 *)((int)this + 0x124);
    *(undefined4 *)((int)this + 0x130) = *(undefined4 *)((int)this + 0x128);
  }
  return;
}


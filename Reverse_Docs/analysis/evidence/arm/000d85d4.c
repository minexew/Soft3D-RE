// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000d85d4
// Existing name: Texture_LoadStxFile
// Exact native signature: int __stdcall Texture_LoadStxFile(Texture * this, wchar16 * path)
// Body: 0x000d85d4..0x000d8733
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000e1b40", "name": "TextureTarget_LoadStx"}]
// callees: [{"address": "000a7578", "name": "AllocateMemory"}, {"address": "000ab4a8", "name": "CloseIoFile"}, {"address": "00098bd4", "name": "CopyWideString"}, {"address": "000a764c", "name": "FreeMemory"}, {"address": "0000f298", "name": "NullLog"}, {"address": "000ac628", "name": "OpenIoFile"}, {"address": "000d818c", "name": "ParseStxTexture"}, {"address": "000ab864", "name": "ReadIoFile"}, {"address": "000ab068", "name": "ResolveGamePath"}, {"address": "000ab600", "name": "SeekIoFile"}, {"address": "000ab69c", "name": "TellIoFile"}, {"address": "000d8744", "name": "Texture_Reset"}]
// refs: ["0x00000000<0x00153bbc", "0x00000010<0x00153c70", "0x00000040<0x00153c78", "0x0000f298", "0x00098bd4", "0x000a7578", "0x000a764c", "0x000ab068", "0x000ab4a8", "0x000ab600", "0x000ab69c", "0x000ab864", "0x000ac628", "0x000d818c", "0x000d8640", "0x000d8688", "0x000d86b8", "0x000d8720", "0x000d8728", "0x000d8734", "0x000d8738", "0x000d873c", "0x000d8740", "0x000d8744", "0x00153bbc", "0x00153c1c", "0x00153c70", "0x00153c78", "0x0015bbbc<0x000d873c", "0x0015bc1c<0x000d8740", "0x0015bc70<0x000d8734", "0x0015bc78<0x000d8738"]


// Standalone STX loader sharing ParseStxTexture. Native closes the file only on the success path
// before parsing; missing-open, tell and allocation early returns leave it open. Portable closes
// every path to avoid host descriptor leaks.

int Texture_LoadStxFile(Texture *this,wchar16 *path)

{
  uint uVar1;
  void *destination;
  int local_22c;
  wchar16 awStack_218 [256];
  wchar16 *local_18;
  Texture *local_14;
  
  local_18 = path;
  local_14 = this;
  Texture_Reset(this);
  CopyWideString(awStack_218,local_18);
  ResolveGamePath(awStack_218);
  uVar1 = OpenIoFile(&local_14->io,awStack_218,(wchar16 *)PTR_DAT_000d8734);
  if (uVar1 == 0) {
    NullLog((wchar16 *)PTR_u_Texture_CreateFromFile__s__can__000d8738,local_18);
    local_22c = 3;
  }
  else {
    SeekIoFile(&local_14->io,0,2);
    uVar1 = TellIoFile(&local_14->io);
    if (uVar1 == 0xffffffff) {
      NullLog((wchar16 *)PTR_u_Texture_CreateFromFile__s__ftel_000d873c,local_18);
      local_22c = 8;
    }
    else {
      destination = AllocateMemory(uVar1);
      if (destination == (void *)0x0) {
        NullLog((wchar16 *)PTR_u_Texture_CreateFromFile__s__memo_000d8740,local_18);
        local_22c = 4;
      }
      else {
        SeekIoFile(&local_14->io,0,0);
        ReadIoFile(&local_14->io,destination,uVar1);
        CloseIoFile(&local_14->io);
        local_22c = ParseStxTexture(local_14,destination);
        if (destination != (void *)0x0) {
          FreeMemory(destination);
        }
      }
    }
  }
  return local_22c;
}


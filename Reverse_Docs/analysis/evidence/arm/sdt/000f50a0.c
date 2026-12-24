// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000f50a0
// Existing name: ParseStrSdtTable
// Exact native signature: void __stdcall ParseStrSdtTable(void * this, char * input)
// Body: 0x000f50a0..0x000f545f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000f4ecc", "name": "LoadStrSdtResource"}]
// callees: [{"address": "000a7578", "name": "AllocateMemory"}, {"address": "000975a4", "name": "ConvertAsciiToWide"}, {"address": "000a7670", "name": "CopyMemory"}, {"address": "00098bd4", "name": "CopyWideString"}, {"address": "000f6838", "name": "DialogManager_InternTextureName"}, {"address": "000a764c", "name": "FreeMemory"}]
// refs: ["0x000975a4", "0x00098bd4", "0x000a7578", "0x000a764c", "0x000a7670", "0x000f510c", "0x000f51f4", "0x000f51fc", "0x000f5240", "0x000f5248", "0x000f5280", "0x000f52b8", "0x000f53a0", "0x000f53bc", "0x000f5408", "0x000f5410", "0x000f5448", "0x000f6838"]


// str.sdt: texture count, reserved second word (5 in real data; skipped and has no consumer),
// 24-byte big-endian-length texture names, then sound count and names.

void ParseStrSdtTable(void *this,char *input)

{
  char *input_00;
  void *pvVar1;
  void *pvVar2;
  int textureNameCount;
  uint nameLengthOrSoundCount;
  uint soundNameLength;
  int copyIndex;
  int soundNameIndex;
  int resourceNameIndex;
  int textureNameIndex;
  uint *cursor;
  
  textureNameCount = *(int *)input;
  cursor = (uint *)(input + 8);
  input_00 = AllocateMemory(0x40);
  pvVar1 = AllocateMemory(textureNameCount << 2);
  for (textureNameIndex = 0; textureNameIndex < textureNameCount;
      textureNameIndex = textureNameIndex + 1) {
    nameLengthOrSoundCount = (uint)CONCAT11((char)*cursor,*(undefined1 *)((int)cursor + 1));
    pvVar2 = AllocateMemory(nameLengthOrSoundCount * 2 + 2);
    *(void **)(textureNameIndex * 4 + (int)pvVar1) = pvVar2;
    CopyMemory(input_00,(void *)((int)cursor + 2),nameLengthOrSoundCount);
    input_00[nameLengthOrSoundCount] = '\0';
    ConvertAsciiToWide(*(wchar16 **)(textureNameIndex * 4 + (int)pvVar1),input_00);
    *(undefined2 *)(nameLengthOrSoundCount * 2 + *(int *)(textureNameIndex * 4 + (int)pvVar1)) = 0;
    cursor = cursor + 6;
  }
  for (resourceNameIndex = 0; resourceNameIndex < textureNameCount;
      resourceNameIndex = resourceNameIndex + 1) {
    DialogManager_InternTextureName(this,*(wchar16 **)(resourceNameIndex * 4 + (int)pvVar1));
  }
  for (resourceNameIndex = 0; resourceNameIndex < textureNameCount;
      resourceNameIndex = resourceNameIndex + 1) {
    FreeMemory(*(void **)(resourceNameIndex * 4 + (int)pvVar1));
  }
  FreeMemory(pvVar1);
  nameLengthOrSoundCount = *cursor;
  cursor = cursor + 1;
  pvVar1 = AllocateMemory(nameLengthOrSoundCount << 2);
  for (soundNameIndex = 0; soundNameIndex < (int)nameLengthOrSoundCount;
      soundNameIndex = soundNameIndex + 1) {
    soundNameLength = (uint)CONCAT11((char)*cursor,*(undefined1 *)((int)cursor + 1));
    pvVar2 = AllocateMemory(soundNameLength * 2 + 2);
    *(void **)(soundNameIndex * 4 + (int)pvVar1) = pvVar2;
    CopyMemory(input_00,(void *)((int)cursor + 2),soundNameLength);
    input_00[soundNameLength] = '\0';
    ConvertAsciiToWide(*(wchar16 **)(soundNameIndex * 4 + (int)pvVar1),input_00);
    *(undefined2 *)(soundNameLength * 2 + *(int *)(soundNameIndex * 4 + (int)pvVar1)) = 0;
    cursor = cursor + 6;
  }
  pvVar2 = AllocateMemory(nameLengthOrSoundCount << 7);
  *(void **)((int)this + 0x2c) = pvVar2;
  for (copyIndex = 0; copyIndex < (int)nameLengthOrSoundCount; copyIndex = copyIndex + 1) {
    CopyWideString((wchar16 *)(copyIndex * 0x80 + *(int *)((int)this + 0x2c)),
                   *(wchar16 **)(copyIndex * 4 + (int)pvVar1));
  }
  for (copyIndex = 0; copyIndex < (int)nameLengthOrSoundCount; copyIndex = copyIndex + 1) {
    FreeMemory(*(void **)(copyIndex * 4 + (int)pvVar1));
  }
  FreeMemory(pvVar1);
  FreeMemory(input_00);
  return;
}


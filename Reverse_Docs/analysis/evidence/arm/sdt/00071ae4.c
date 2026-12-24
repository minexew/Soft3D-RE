// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00071ae4
// Existing name: AudioManager_SetSoundNameTable
// Exact native signature: void __stdcall AudioManager_SetSoundNameTable(void * manager, wchar16 * names)
// Body: 0x00071ae4..0x00071b0f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0006ebc0", "name": "GameEngine_Init"}]
// callees: []
// refs: []


// Stores the base pointer for indexed sound/music lookup. GameEngine_Init passes GameEngine +
// 0x82a8, one 0x80-byte slot before the first name written by InitializeSoundResourceNames.

void AudioManager_SetSoundNameTable(void *manager,wchar16 *names)

{
  *(wchar16 **)manager = names;
  return;
}


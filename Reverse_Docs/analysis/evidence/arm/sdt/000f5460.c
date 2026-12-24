// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000f5460
// Existing name: AudioManager_PlaySoundByIndex
// Exact native signature: undefined __stdcall AudioManager_PlaySoundByIndex(int param_1, int param_2, byte param_3)
// Body: 0x000f5460..0x000f54af
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "00113950", "name": "AudioManager_PlaySoundByName"}]
// refs: ["0x00113950"]


void AudioManager_PlaySoundByIndex(int param_1,int param_2,byte param_3)

{
  AudioManager_PlaySoundByName
            (*(AudioManager **)(param_1 + 0x28),
             (wchar16 *)(param_2 * 0x80 + *(int *)(param_1 + 0x2c)),param_3);
  return;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x001145f0
// Existing name: GetAudioDataPcmBuffer
// Exact native signature: undefined4 __stdcall GetAudioDataPcmBuffer(int param_1)
// Body: 0x001145f0..0x00114617
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00113820", "name": "AudioManager_PlayMusic"}, {"address": "00113950", "name": "AudioManager_PlaySoundByName"}, {"address": "00113b84", "name": "AudioManager_PlaySoundData"}]
// callees: []
// refs: []


undefined4 GetAudioDataPcmBuffer(int param_1)

{
  return *(undefined4 *)(param_1 + 0x130);
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x001145c8
// Existing name: GetAudioDataPcmSampleCount
// Exact native signature: uint __stdcall GetAudioDataPcmSampleCount(void * this)
// Body: 0x001145c8..0x001145ef
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00113820", "name": "AudioManager_PlayMusic"}, {"address": "00113950", "name": "AudioManager_PlaySoundByName"}, {"address": "00113b84", "name": "AudioManager_PlaySoundData"}, {"address": "00113504", "name": "AudioManager_Update"}]
// callees: []
// refs: []


uint GetAudioDataPcmSampleCount(void *this)

{
  return *(uint *)((int)this + 300);
}


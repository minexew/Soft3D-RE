// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00113950
// Existing name: AudioManager_PlaySoundByName
// Exact native signature: int __stdcall AudioManager_PlaySoundByName(AudioManager * manager, wchar16 * name, byte looping)
// Body: 0x00113950..0x00113a63
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000f5460", "name": "AudioManager_PlaySoundByIndex"}, {"address": "001137d4", "name": "AudioManager_PlaySoundByIndex"}, {"address": "00066bc8", "name": "GameSI_PlaySound"}, {"address": "000566cc", "name": "GameUIDlg_Update"}, {"address": "0004dfd0", "name": "HelpDlg_HandleInput"}, {"address": "00017b04", "name": "Lord_UpdateEncounter"}, {"address": "0004f0cc", "name": "MainUIDlg_Update"}, {"address": "0002ec28", "name": "Scene_ReturnToMainMenu"}]
// callees: [{"address": "000a54dc", "name": "AudioPlayer_GetState"}, {"address": "000a540c", "name": "AudioPlayer_Play"}, {"address": "001145f0", "name": "GetAudioDataPcmBuffer"}, {"address": "001145c8", "name": "GetAudioDataPcmSampleCount"}, {"address": "000e4e78", "name": "ResManager_GetResource"}]
// refs: ["0x000a540c", "0x000a54dc", "0x000e4e78", "0x0011398c", "0x001139c8", "0x001139d0", "0x00113a40", "0x00113a50", "0x00113a64", "0x001145c8", "0x001145f0", "0x001577f0", "0x0015f7f0<0x00113a64"]


int AudioManager_PlaySoundByName(AudioManager *manager,wchar16 *name,byte looping)

{
  void *this;
  int iVar1;
  short *pcm;
  uint pcmSampleCount;
  int local_2c;
  
  if ((manager->nEffectsVolume != 0) &&
     (this = ResManager_GetResource
                       (manager->pResourceManager,0,3,name,(wchar16 *)PTR_u___audio__00113a64),
     this != (void *)0x0)) {
    for (local_2c = 1; local_2c < 0x10; local_2c = local_2c + 1) {
      iVar1 = AudioPlayer_GetState(manager->pPlayer,local_2c);
      if (iVar1 == 1) {
        pcm = (short *)GetAudioDataPcmBuffer((int)this);
        pcmSampleCount = GetAudioDataPcmSampleCount(this);
        AudioPlayer_Play(manager->pPlayer,pcm,pcmSampleCount,local_2c,manager->nEffectsVolume,
                         (uint)looping);
        return local_2c;
      }
    }
  }
  return -1;
}


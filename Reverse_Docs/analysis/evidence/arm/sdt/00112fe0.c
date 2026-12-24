// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00112fe0
// Existing name: AudioManager_Ctor
// Exact native signature: AudioManager * __stdcall AudioManager_Ctor(AudioManager * manager, void * resourceManager)
// Body: 0x00112fe0..0x00113187
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000f1584", "name": "S3dEngine_ctor"}]
// callees: [{"address": "00113e5c", "name": "AudioManager_SetEffectsVolume"}, {"address": "00113ddc", "name": "AudioManager_SetMusicVolume"}, {"address": "000a524c", "name": "AudioPlayer_Ctor"}, {"address": "000a5364", "name": "AudioPlayer_Init"}, {"address": "000a55dc", "name": "AudioPlayer_SetMasterVolume"}, {"address": "000a76dc", "name": "FillMemory"}, {"address": "00013860", "name": "FixedVec3_Zero"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "00114618", "name": "PointerVector_CtorDuplicate4"}, {"address": "0000f1b4", "name": "S3dLog_Ctor"}, {"address": "0013a2d4", "name": "operator_new"}]
// refs: ["0x0000f1b4", "0x00010d98", "0x00013860", "0x000a524c", "0x000a5364", "0x000a55dc", "0x000a76dc", "0x001130e4", "0x00113ddc", "0x00113e5c", "0x00114618", "0x0013a2d4"]


AudioManager * AudioManager_Ctor(AudioManager *manager,void *resourceManager)

{
  AudioPlayer *player;
  
  manager->pSoundNameTable = (void *)0x0;
  Fixed_Set(&manager->nFadeCurrent,0xff0000);
  Fixed_Set(&manager->nFadeStep,0);
  manager->nFadeRemaining = 0;
  manager->nFadeDuration = 0;
  FixedVec3_Zero(manager->aUnknown24);
  manager->pResourceManager = resourceManager;
  manager->pMusicData = (void *)0x0;
  PointerVector_CtorDuplicate4(&(manager->instances).nCount,0,4);
  S3dLog_Ctor((s3dLog *)manager->aLog);
  player = operator_new(4);
  if (player != (AudioPlayer *)0x0) {
    AudioPlayer_Ctor(player);
  }
  manager->pPlayer = player;
  AudioPlayer_Init(manager->pPlayer);
  AudioPlayer_SetMasterVolume(manager->pPlayer,0xff);
  AudioManager_SetMusicVolume(manager,0xff);
  AudioManager_SetEffectsVolume(manager,0xff);
  FillMemory(manager->aScheduledInstances,0,0x40);
  return manager;
}


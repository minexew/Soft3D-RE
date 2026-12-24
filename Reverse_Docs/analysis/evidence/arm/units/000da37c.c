// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000da37c
// Existing name: VisUnit_StopSound
// Exact native signature: void __stdcall VisUnit_StopSound(undefined this)
// Body: 0x000da37c..0x000da417
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0008cc00", "name": "BullyDay3_BeginAttack"}, {"address": "0008ed8c", "name": "BullyDay3_Die"}, {"address": "0008d230", "name": "BullyDay3_ReceivePlayerAttack"}, {"address": "0008c700", "name": "BullyDay3_Update"}, {"address": "0008d86c", "name": "BullyDay3_UpdateCharge"}, {"address": "0008e084", "name": "BullyDay3_UpdateQte"}, {"address": "00024838", "name": "BullyDay5_ReceivePlayerAttack"}, {"address": "00023f0c", "name": "BullyDay5_Update"}, {"address": "00024b08", "name": "BullyDay5_UpdateChargeAttack"}, {"address": "00021780", "name": "DarkKen_Update"}, {"address": "00074cd0", "name": "Enemy_BeginAttack"}, {"address": "000752f0", "name": "Enemy_Damage"}, {"address": "0007561c", "name": "Enemy_Die"}, {"address": "00072cf0", "name": "Enemy_Reset"}, {"address": "00075840", "name": "Enemy_SetNavigationEnabled"}, {"address": "00072dc4", "name": "Enemy_Spawn"}, {"address": "00074004", "name": "Enemy_StopMotion"}, {"address": "00072304", "name": "Enemy_StopSound"}, {"address": "0007388c", "name": "Enemy_Update"}, {"address": "00074644", "name": "Enemy_UpdateIdle"}, {"address": "00092c0c", "name": "FatMaid_Update"}, {"address": "0001ea84", "name": "Kate_UpdateIdle"}, {"address": "00090978", "name": "Lamper_BeginAttack"}, {"address": "00090a40", "name": "Lamper_ReceivePlayerAttack"}, {"address": "00090634", "name": "Lamper_Spawn"}, {"address": "0001be70", "name": "Lord_BeginAttack"}, {"address": "0001d974", "name": "Lord_Die"}, {"address": "0001c8b0", "name": "Lord_ReceivePlayerAttack"}, {"address": "0001d9f8", "name": "Lord_SetNavigationEnabled"}, {"address": "0001bb98", "name": "Lord_Update"}, {"address": "00017b04", "name": "Lord_UpdateEncounter"}, {"address": "00033120", "name": "PlayerStateSet_CRun_Exit"}, {"address": "0003cf38", "name": "Player_BeginHide"}, {"address": "000143f0", "name": "Sam_Die"}, {"address": "000126d8", "name": "Victor_ReceivePlayerAttack"}, {"address": "000124b8", "name": "Victor_Update"}, {"address": "00012988", "name": "Victor_UpdateLeap"}, {"address": "000da218", "name": "VisUnit_PlaySoundByIndex"}, {"address": "000da08c", "name": "VisUnit_PlaySoundData"}, {"address": "00091614", "name": "Weed_ReceivePlayerAttack"}]
// callees: [{"address": "001143e8", "name": "AudioManager_RemoveSoundInstance"}, {"address": "00031ccc", "name": "AudioManager_StopVoice"}]
// refs: ["0x00031ccc", "0x000da3e0", "0x000da404", "0x000da410", "0x001143e8"]


// Stops direct voice or removes positional instance by list index.

void VisUnit_StopSound(int param_1)

{
  if (*(int *)(param_1 + 0x84) == 0) {
    if (*(int *)(param_1 + 0x88) != -1) {
      AudioManager_StopVoice(*(int *)(param_1 + 0x80),*(int *)(param_1 + 0x88));
    }
    *(undefined4 *)(param_1 + 0x88) = 0xffffffff;
  }
  else if ((*(int *)(param_1 + 0x8c) != 0) && (-1 < *(int *)(*(int *)(param_1 + 0x8c) + 0x34))) {
    AudioManager_RemoveSoundInstance
              (*(AudioManager **)(param_1 + 0x80),*(int *)(*(int *)(param_1 + 0x8c) + 0x34));
  }
  return;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000da08c
// Existing name: VisUnit_PlaySoundData
// Exact native signature: undefined4 __stdcall VisUnit_PlaySoundData(undefined this, void * data, char looping)
// Body: 0x000da08c..0x000da217
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00082688", "name": "Breakable_Update"}, {"address": "0008cc00", "name": "BullyDay3_BeginAttack"}, {"address": "0008d230", "name": "BullyDay3_ReceivePlayerAttack"}, {"address": "0008d86c", "name": "BullyDay3_UpdateCharge"}, {"address": "0008c854", "name": "BullyDay3_UpdateIdle"}, {"address": "0008e084", "name": "BullyDay3_UpdateQte"}, {"address": "00024838", "name": "BullyDay5_ReceivePlayerAttack"}, {"address": "00024b08", "name": "BullyDay5_UpdateChargeAttack"}, {"address": "000240b4", "name": "BullyDay5_UpdateIdle"}, {"address": "000251c0", "name": "BullyDay5_UpdatePickup"}, {"address": "000252e0", "name": "BullyDay5_UpdateSlam"}, {"address": "0002558c", "name": "BullyDay5_UpdateThrow"}, {"address": "000257c4", "name": "BullyDay5_UpdateThrownSaw"}, {"address": "00021220", "name": "DarkKen_UpdateAttack"}, {"address": "00020df8", "name": "DarkKen_UpdateIdle"}, {"address": "00074cd0", "name": "Enemy_BeginAttack"}, {"address": "00073dd8", "name": "Enemy_BeginChase"}, {"address": "000752f0", "name": "Enemy_Damage"}, {"address": "0007561c", "name": "Enemy_Die"}, {"address": "00075840", "name": "Enemy_SetNavigationEnabled"}, {"address": "00074090", "name": "Enemy_UpdateAlertDelay"}, {"address": "00092f4c", "name": "FatMaid_UpdateProjectile"}, {"address": "0009292c", "name": "FatMaid_UpdateThrow"}, {"address": "00090978", "name": "Lamper_BeginAttack"}, {"address": "0001be70", "name": "Lord_BeginAttack"}, {"address": "0001c8b0", "name": "Lord_ReceivePlayerAttack"}, {"address": "0001d9f8", "name": "Lord_SetNavigationEnabled"}, {"address": "0001ccdc", "name": "Lord_TryBeginLeap"}, {"address": "00017b04", "name": "Lord_UpdateEncounter"}, {"address": "0001ce80", "name": "Lord_UpdateLeap"}, {"address": "000357c8", "name": "PlayerStateSet_CPush_Enter"}, {"address": "00035e88", "name": "PlayerStateSet_CPush_Update"}, {"address": "000143f0", "name": "Sam_Die"}, {"address": "000126d8", "name": "Victor_ReceivePlayerAttack"}, {"address": "000132d0", "name": "Victor_UpdateChase"}, {"address": "00013050", "name": "Victor_UpdateIdle"}, {"address": "00012988", "name": "Victor_UpdateLeap"}, {"address": "00091614", "name": "Weed_ReceivePlayerAttack"}]
// callees: [{"address": "00114138", "name": "AudioManager_AddSoundInstance"}, {"address": "00113b84", "name": "AudioManager_PlaySoundData"}, {"address": "00010f08", "name": "FixedVec3_Copy"}, {"address": "00116d04", "name": "SoundInstance_Ctor"}, {"address": "00116de8", "name": "SoundInstance_Initialize"}, {"address": "000da37c", "name": "VisUnit_StopSound"}, {"address": "0013a2d4", "name": "operator_new"}]
// refs: ["0x00010f08", "0x000da0c4", "0x000da144", "0x000da178", "0x000da1cc", "0x000da200", "0x000da20c", "0x000da37c", "0x00113b84", "0x00114138", "0x00116d04", "0x00116de8", "0x0013a2d4", "0xffffffd8"]


// Play audio data. Null data returns -1 before StopSound. Existing positional SoundInstance is
// reused with direct data/looping stores; Initialize runs only after allocation. This preserves
// distance/volume/ownership/voice/list state across replay.

undefined4 VisUnit_PlaySoundData(int param_1,void *param_2,byte param_3)

{
  SoundInstance *instance;
  int iVar1;
  undefined4 local_28;
  
  if (param_2 == (void *)0x0) {
    local_28 = 0xffffffff;
  }
  else {
    VisUnit_StopSound(param_1);
    if (*(int *)(param_1 + 0x84) == 0) {
      iVar1 = AudioManager_PlaySoundData(*(AudioManager **)(param_1 + 0x80),param_2,param_3);
      *(int *)(param_1 + 0x88) = iVar1;
      if (param_3 == 0) {
        *(undefined4 *)(param_1 + 0x88) = 0xffffffff;
      }
    }
    else {
      if (*(int *)(param_1 + 0x8c) == 0) {
        instance = operator_new(0x38);
        if (instance != (SoundInstance *)0x0) {
          SoundInstance_Ctor(instance);
        }
        *(SoundInstance **)(param_1 + 0x8c) = instance;
        SoundInstance_Initialize
                  (*(SoundInstance **)(param_1 + 0x8c),*(AudioManager **)(param_1 + 0x80),param_2,
                   (uint)param_3,0);
      }
      *(void **)(*(int *)(param_1 + 0x8c) + 0x2c) = param_2;
      *(uint *)(*(int *)(param_1 + 0x8c) + 0x28) = (uint)param_3;
      FixedVec3_Copy((undefined4 *)(*(int *)(param_1 + 0x8c) + 4),(undefined4 *)(param_1 + 0xc));
      AudioManager_AddSoundInstance
                (*(AudioManager **)(param_1 + 0x80),*(SoundInstance **)(param_1 + 0x8c));
    }
    local_28 = *(undefined4 *)(param_1 + 0x88);
  }
  return local_28;
}


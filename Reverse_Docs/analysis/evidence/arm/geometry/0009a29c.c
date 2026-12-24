// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0009a29c
// Existing name: Random_Next
// Exact native signature: int __stdcall Random_Next(RandomGenerator * random)
// Body: 0x0009a29c..0x0009a30f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00083364", "name": "Boss_Update"}, {"address": "000fdb54", "name": "Bsp_UpdateLightStylesRandom"}, {"address": "0008cc00", "name": "BullyDay3_BeginAttack"}, {"address": "0008d230", "name": "BullyDay3_ReceivePlayerAttack"}, {"address": "0008c854", "name": "BullyDay3_UpdateIdle"}, {"address": "000244e8", "name": "BullyDay5_UpdateChase"}, {"address": "000240b4", "name": "BullyDay5_UpdateIdle"}, {"address": "0007a1ac", "name": "CameraController_Update"}, {"address": "00021780", "name": "DarkKen_Update"}, {"address": "00020df8", "name": "DarkKen_UpdateIdle"}, {"address": "0005443c", "name": "EnemyBloodSplat_BlendLightmap"}, {"address": "00054294", "name": "EnemyBloodSplat_Trigger"}, {"address": "000752f0", "name": "Enemy_Damage"}, {"address": "00074090", "name": "Enemy_UpdateAlertDelay"}, {"address": "00074204", "name": "Enemy_UpdateWaitTimer"}, {"address": "000925b0", "name": "FatMaid_UpdateChase"}, {"address": "00092f4c", "name": "FatMaid_UpdateProjectile"}, {"address": "0001be70", "name": "Lord_BeginAttack"}, {"address": "0001ce80", "name": "Lord_UpdateLeap"}, {"address": "00052570", "name": "Maid3_Spawn"}, {"address": "0000dc98", "name": "MyClientSession_HandleResponse"}, {"address": "00036158", "name": "PlayerStateSet_CQTE_Update"}, {"address": "00014ec4", "name": "Prisoner_Update"}, {"address": "0002d100", "name": "Scene_Update"}, {"address": "00012560", "name": "Victor_BeginAttack"}, {"address": "000132d0", "name": "Victor_UpdateChase"}, {"address": "00013050", "name": "Victor_UpdateIdle"}, {"address": "00091614", "name": "Weed_ReceivePlayerAttack"}, {"address": "00010080", "name": "Worm_Spawn"}]
// callees: []
// refs: []


// RandomGenerator::Next. ARM shift/add network forms state = state*0x343fd + 0x269ec3 modulo 2^32;
// ASR 16, LSL 11, LSR 11 returns (state >> 16) & 0x7fff.

int Random_Next(RandomGenerator *random)

{
  uint uVar1;
  
  uVar1 = random->dwSeed * 0x343fd + 0x269ec3;
  random->dwSeed = uVar1;
  return (int)uVar1 >> 0x10 & 0x7fff;
}


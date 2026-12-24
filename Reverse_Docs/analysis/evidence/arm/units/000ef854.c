// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000ef854
// Existing name: GameUnitManager_FindUnit
// Exact native signature: GameUnit * __stdcall GameUnitManager_FindUnit(GameUnitManager * this, int bucket, int id)
// Body: 0x000ef854..0x000ef8db
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0006b884", "name": "GameSI_AddEnemyWaypoint"}, {"address": "00069c30", "name": "GameSI_AddItemTriggerItem"}, {"address": "0006b710", "name": "GameSI_AddStayBoxEnemy"}, {"address": "00069eec", "name": "GameSI_AddTalkTriggerCamera"}, {"address": "0006a020", "name": "GameSI_AddTalkTriggerLine"}, {"address": "0006c08c", "name": "GameSI_AddThing"}, {"address": "0006af04", "name": "GameSI_AttackEnemy"}, {"address": "000695f8", "name": "GameSI_ClearActTriggerSelection"}, {"address": "0006ba48", "name": "GameSI_ClearEnemyWaypoints"}, {"address": "0006d198", "name": "GameSI_ConsumeBreakableEvent"}, {"address": "0006cfec", "name": "GameSI_DestroyThing"}, {"address": "0006979c", "name": "GameSI_EnableActTrigger"}, {"address": "000692d0", "name": "GameSI_EnableDoorTrigger"}, {"address": "00069a9c", "name": "GameSI_EnableHideTrigger"}, {"address": "00069ca0", "name": "GameSI_EnableItemTrigger"}, {"address": "00068f34", "name": "GameSI_EnablePickTrigger"}, {"address": "0006a1d8", "name": "GameSI_EnableTalkTrigger"}, {"address": "0006ad44", "name": "GameSI_EnemyBoundsInside"}, {"address": "0006ac1c", "name": "GameSI_EnemyHearSound"}, {"address": "0006ae9c", "name": "GameSI_FollowEnemy"}, {"address": "00069578", "name": "GameSI_GetActTriggerSelection"}, {"address": "0006a834", "name": "GameSI_GetEnemyAttackPower"}, {"address": "0006a6f8", "name": "GameSI_GetEnemyHealth"}, {"address": "0006d600", "name": "GameSI_GetMagicCubeOrientation"}, {"address": "0006c85c", "name": "GameSI_GetThingAnimationTime"}, {"address": "0006bb34", "name": "GameSI_IsEnemyAlerted"}, {"address": "0006a5cc", "name": "GameSI_IsEnemyAnimationFinished"}, {"address": "0006a64c", "name": "GameSI_IsEnemyRemoved"}, {"address": "00068d8c", "name": "GameSI_IsEventTriggerInside"}, {"address": "0006a0cc", "name": "GameSI_IsTalkTriggerActive"}, {"address": "0006a14c", "name": "GameSI_IsTalkTriggerCompleted"}, {"address": "0006c8c0", "name": "GameSI_IsThingAnimationFinished"}, {"address": "0006c788", "name": "GameSI_IsThingAnimationPaused"}, {"address": "0006c5cc", "name": "GameSI_IsThingVisible"}, {"address": "0006ab0c", "name": "GameSI_MoveEnemyTo"}, {"address": "0006ce18", "name": "GameSI_MoveThing"}, {"address": "0006cf08", "name": "GameSI_MoveThingTowards"}, {"address": "0006b138", "name": "GameSI_PauseEnemy"}, {"address": "0006a408", "name": "GameSI_PersistEnemy"}, {"address": "000680c0", "name": "GameSI_PlayerHearEnemy"}, {"address": "00068174", "name": "GameSI_PlayerHearThing"}, {"address": "0006afa0", "name": "GameSI_RemoveEnemy"}, {"address": "0006cb34", "name": "GameSI_RotateThingX"}, {"address": "0006cbec", "name": "GameSI_RotateThingY"}, {"address": "0006cca4", "name": "GameSI_RotateThingZ"}, {"address": "00069660", "name": "GameSI_SetActTriggerCamera"}, {"address": "00069450", "name": "GameSI_SetActTriggerOptionCount"}, {"address": "000694b8", "name": "GameSI_SetActTriggerString"}, {"address": "0006ca54", "name": "GameSI_SetBreakableSound"}, {"address": "00069200", "name": "GameSI_SetDoorTriggerItem"}]
// callees: [{"address": "0003e6f8", "name": "GameUnitManager_GetBucket"}]
// refs: ["0x0003e6f8", "0x000ef88c", "0x000ef8b8", "0x000ef8c8"]


// Finds a unit by id in one bucket.

GameUnit * GameUnitManager_FindUnit(GameUnitManager *this,int bucket,int id)

{
  GameUnitManagerBucket *pGVar1;
  GameUnit *local_24;
  
  pGVar1 = GameUnitManager_GetBucket(this,bucket);
  local_24 = pGVar1->pFirst;
  while( true ) {
    if (local_24 == (GameUnit *)0x0) {
      return (GameUnit *)0x0;
    }
    if (local_24->nUnitId == id) break;
    local_24 = local_24->pNextUnit;
  }
  return local_24;
}


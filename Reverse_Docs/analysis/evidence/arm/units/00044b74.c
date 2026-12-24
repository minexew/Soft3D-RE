// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00044b74
// Existing name: MyGameUnitMgr_AddThing
// Exact native signature: void __stdcall MyGameUnitMgr_AddThing(void * this, int unitId, char thingType, char variant, uchar collisionEnabled, wchar16 * modelName, Vec3 * position, Vec3 * axisX, Vec3 * axisY, Vec3 * axisZ)
// Body: 0x00044b74..0x00045043
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: [{"address": "00044ba8", "name": "switchD", "relative_offset": 52, "source": "ANALYSIS"}, {"address": "00044bc0", "name": "caseD_0", "relative_offset": 76, "source": "ANALYSIS"}, {"address": "00044c4c", "name": "caseD_1", "relative_offset": 216, "source": "ANALYSIS"}, {"address": "00044cf4", "name": "caseD_2", "relative_offset": 384, "source": "ANALYSIS"}, {"address": "00044d7c", "name": "caseD_3", "relative_offset": 520, "source": "ANALYSIS"}, {"address": "00044e08", "name": "default", "relative_offset": 660, "source": "ANALYSIS"}]
// callers: [{"address": "0006c08c", "name": "GameSI_AddThing"}, {"address": "000167b0", "name": "Lord_Spawn"}, {"address": "00017b04", "name": "Lord_UpdateEncounter"}, {"address": "00047198", "name": "MyGameUnitMgr_SpawnMapItems"}]
// callees: [{"address": "000825dc", "name": "Breakable_Ctor"}, {"address": "00010f08", "name": "FixedVec3_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "00049860", "name": "GameUnitManager_AddUnit"}, {"address": "00010ec8", "name": "ObjectGroup_GetObject"}, {"address": "000ea96c", "name": "Object_UpdateTransform"}, {"address": "0003f8d0", "name": "Pickable_Ctor"}, {"address": "00032338", "name": "Pushable_Ctor"}, {"address": "000db698", "name": "Things_CtorDuplicate"}, {"address": "000db9a4", "name": "Things_UpdateCurrentLeaf"}, {"address": "000d9374", "name": "VisUnit_LoadObjects"}, {"address": "00010dd0", "name": "VisUnit_LoadTextureOverride"}, {"address": "000d9f60", "name": "VisUnit_SetMaterialIntensityBounce"}, {"address": "0003179c", "name": "VisUnit_SetUnitManager"}, {"address": "0013a2d4", "name": "operator_new"}, {"address": "00098e2c", "name": "wcscmp"}]
// refs: ["0x00010d98", "0x00010dd0", "0x00010ec8", "0x00010f08", "0x0003179c", "0x00032338", "0x0003f8d0", "0x00044bb0", "0x00044bc0<0x00044bb0", "0x00044c40", "0x00044ccc", "0x00044d70", "0x00044e00", "0x00044e08", "0x00044e90", "0x00044eb8", "0x00044f08", "0x00044f2c", "0x0004503c", "0x00045044", "0x00045048", "0x0004504c", "0x00045050", "0x00045054", "0x00045058", "0x00049860", "0x000825dc", "0x00098e2c", "0x000d9374", "0x000d9f60", "0x000db698", "0x000db9a4", "0x000ea96c", "0x00136204", "0x0013a2d4", "0x0013e1cc<0x00045044", "0x0013e1dc<0x00045048", "0x0013e1f0<0x0004504c", "0x0013e204<0x00045050", "0x0013e218<0x00045054", "0x0013e22c<0x00045058", "0xffffffb0", "0xffffffd8"]


// Creates Things variants 0/1/2/3 as Things/Breakable/Pushable/Pickable. Breakable receives player
// and required weapon; Pickable receives manager, intensity bounce 0..0xe666 over period 10, and
// disabled collision.

void MyGameUnitMgr_AddThing
               (void *this,int unitId,char thingType,char variant,uchar collisionEnabled,
               wchar16 *modelName,Vec3 *position,Vec3 *axisX,Vec3 *axisY,Vec3 *axisZ)

{
  int iVar1;
  Object *this_00;
  Fixed local_34;
  Fixed local_30;
  int local_2c;
  BreakableLayout *local_28;
  char local_22;
  char local_21;
  int local_20;
  GameUnitManager *local_1c;
  
  local_22 = variant;
  local_21 = thingType;
  local_20 = unitId;
  local_1c = this;
  switch(thingType) {
  case '\0':
    local_28 = operator_new(0x684);
    if (local_28 != (BreakableLayout *)0x0) {
      Things_CtorDuplicate
                ((Things *)local_28,local_1c->pResources,3,(Renderer *)local_1c->pAudio,
                 (AudioManager *)local_1c->pRenderer,local_1c->pBsp);
    }
    break;
  case '\x01':
    local_28 = operator_new(0x694);
    if (local_28 != (BreakableLayout *)0x0) {
      Breakable_Ctor(local_28,local_1c->pResources,3,local_1c->pRenderer,local_1c->pAudio,
                     local_1c->pBsp);
    }
    local_28->pPlayer = (Player *)local_1c[6].queryResult.aUnits[0xb];
    local_28->nRequiredWeapon = (int)local_22;
    break;
  case '\x02':
    local_28 = operator_new(0x690);
    if (local_28 != (BreakableLayout *)0x0) {
      Pushable_Ctor((PushableLayout *)local_28,local_1c->pResources,3,local_1c->pRenderer,
                    local_1c->pAudio,local_1c->pBsp);
    }
    break;
  case '\x03':
    local_28 = operator_new(0x690);
    if (local_28 != (BreakableLayout *)0x0) {
      Pickable_Ctor((Things *)local_28,local_1c->pResources,3,(AudioManager *)local_1c->pRenderer,
                    (Renderer *)local_1c->pAudio,local_1c->pBsp,local_1c);
    }
  }
  local_2c = VisUnit_LoadObjects((VisUnit *)local_28,modelName,(wchar16 *)0x0,1);
  (**(code **)((int)(((PhysicUnit *)&local_28->pVtable)->base_VisUnit).base_GameUnit.
                    base_MsgReceiverInterface.pVtable + 0x34))(local_28,0);
  if (*(char *)(local_1c[0x181].queryResult.aUnits[1][1].nCollisionEnabled + 0x1ee4) == '\0') {
    if (*(char *)(local_1c[0x181].queryResult.aUnits[1][1].nCollisionEnabled + 0x1ee5) != '\0') {
      iVar1 = wcscmp((ushort *)modelName,(ushort *)PTR_u_r_ken_a_00045044);
      if (iVar1 == 0) {
        VisUnit_LoadTextureOverride((VisUnit *)local_28,0,(wchar16 *)PTR_u_dj_ken_ac_00045054);
      }
      else {
        iVar1 = wcscmp((ushort *)modelName,(ushort *)PTR_u_r_kenh_a_0004504c);
        if (iVar1 == 0) {
          VisUnit_LoadTextureOverride((VisUnit *)local_28,0,(wchar16 *)PTR_u_dj_ken_bc_00045058);
        }
      }
    }
  }
  else {
    iVar1 = wcscmp((ushort *)modelName,(ushort *)PTR_u_r_ken_a_00045044);
    if (iVar1 == 0) {
      VisUnit_LoadTextureOverride((VisUnit *)local_28,0,(wchar16 *)PTR_u_dj_ken_ab_00045048);
    }
    else {
      iVar1 = wcscmp((ushort *)modelName,(ushort *)PTR_u_r_kenh_a_0004504c);
      if (iVar1 == 0) {
        VisUnit_LoadTextureOverride((VisUnit *)local_28,0,(wchar16 *)PTR_u_dj_ken_bb_00045050);
      }
    }
  }
  *(int *)&local_28->field_0x8 = local_20;
  FixedVec3_Copy((undefined4 *)&local_28->field_0xc,&position->nX);
  (**(code **)((int)(((PhysicUnit *)&local_28->pVtable)->base_VisUnit).base_GameUnit.
                    base_MsgReceiverInterface.pVtable + 0x40))(local_28,axisX);
  (**(code **)((int)(((PhysicUnit *)&local_28->pVtable)->base_VisUnit).base_GameUnit.
                    base_MsgReceiverInterface.pVtable + 0x44))(local_28,axisY);
  (**(code **)((int)(((PhysicUnit *)&local_28->pVtable)->base_VisUnit).base_GameUnit.
                    base_MsgReceiverInterface.pVtable + 0x48))(local_28,axisZ);
  this_00 = ObjectGroup_GetObject(*(ObjectGroup **)&local_28->field_0x54,0);
  Object_UpdateTransform(this_00);
  *(uint *)&local_28->field_0x50 = (uint)collisionEnabled;
  VisUnit_SetUnitManager((int)local_28,local_1c);
  Things_UpdateCurrentLeaf((Things *)local_28);
  GameUnitManager_AddUnit(local_1c,(GameUnit *)local_28,2);
  if (local_21 == '\x03') {
    Fixed_Set(&local_30,0);
    Fixed_Set(&local_34,0xe666);
    VisUnit_SetMaterialIntensityBounce((VisUnit *)local_28,local_30,local_34,10);
    *(undefined4 *)&local_28->field_0x50 = 0;
  }
  return;
}


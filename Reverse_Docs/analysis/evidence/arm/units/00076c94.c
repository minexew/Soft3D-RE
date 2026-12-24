// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00076c94
// Existing name: Creature_NavigateTo
// Exact native signature: bool __stdcall Creature_NavigateTo(Creature * this, Vec3 * target, Fixed radius)
// Body: 0x00076c94..0x00077817
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00038ffc", "name": "Player_NavigateTo"}]
// callees: [{"address": "0003e608", "name": "BspTraceResult_Assign"}, {"address": "00106dd8", "name": "Bsp_FindNearestPathNode"}, {"address": "00077c4c", "name": "Bsp_GetPathNode"}, {"address": "00011378", "name": "Bsp_Trace"}, {"address": "0001155c", "name": "FixedAbs"}, {"address": "00013af4", "name": "FixedAddAssign"}, {"address": "00013ab4", "name": "FixedGreaterEqual"}, {"address": "0001de6c", "name": "FixedLess"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "00013be0", "name": "FixedVec3_AddAssign"}, {"address": "00010f08", "name": "FixedVec3_Copy"}, {"address": "000112c4", "name": "FixedVec3_CopyCtor"}, {"address": "001296f4", "name": "FixedVec3_DistanceSquared"}, {"address": "00127b90", "name": "FixedVec3_Normalize"}, {"address": "000110d8", "name": "FixedVec3_Scale"}, {"address": "00013c7c", "name": "FixedVec3_ScaleAssign"}, {"address": "00011054", "name": "FixedVec3_Subtract"}, {"address": "00011750", "name": "FixedVec3_ZeroDuplicate"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "000117d4", "name": "Fixed_SubtractAssign"}, {"address": "00011278", "name": "ObjectBounds_CopyCtor"}]
// refs: ["0x00008000", "0x00010000", "0x00010d60", "0x00010d98", "0x00010f08", "0x00011054", "0x000110d8", "0x00011158", "0x00011278", "0x000112c4", "0x00011378", "0x0001155c", "0x00011750", "0x000117d4", "0x00013ab4", "0x00013af4", "0x00013be0", "0x00013c7c", "0x0001de6c", "0x0003e608", "0x00076d74", "0x00076ea0", "0x00076fd8", "0x000770ec", "0x00077184", "0x000771c0", "0x0007728c", "0x0007733c", "0x000773c8", "0x000773d4", "0x00077404", "0x00077470", "0x0007748c", "0x000774d0", "0x00077574", "0x00077594", "0x00077690", "0x000777b0", "0x00077804", "0x00077c4c", "0x00106dd8", "0x00127b90", "0x001296f4"]


// WARNING: Type propagation algorithm not settling
// P12 ARM-verified NavigateTo: direct/retry/fallback paths and velocity normalization remain as
// recovered. For nearest-node traces, the copied bounds have X/Z minima overwritten with -0x11999
// and maxima with +0x11999; they are NOT expanded from actor bounds. See 0x76fec-0x77088.
// Current-node arrival requires squared distance >=0 and <0x10000. Correcting this distinction
// resolves D2-B003.

bool Creature_NavigateTo(Creature *this,Vec3 *target,Fixed radius)

{
  bool bVar1;
  bool bVar2;
  int iStack_198;
  int local_194;
  int iStack_190;
  int local_18c;
  int iStack_188;
  int local_184;
  undefined4 uStack_180;
  undefined4 uStack_17c;
  BspTraceResult BStack_178;
  undefined4 uStack_148;
  BspPathNode *local_144;
  BspPathPair *local_140;
  ushort uStack_13c;
  char local_139;
  undefined4 uStack_138;
  undefined4 uStack_134;
  int iStack_130;
  int local_12c;
  undefined4 uStack_128;
  undefined4 uStack_124;
  undefined4 uStack_120;
  BspPathNode *local_11c;
  BspPathNode *local_118;
  undefined4 uStack_114;
  undefined4 uStack_110;
  undefined4 uStack_10c;
  undefined4 uStack_108;
  undefined4 uStack_104;
  undefined1 auStack_100 [52];
  Fixed local_cc;
  Vec3 VStack_c8;
  Vec3 VStack_b8;
  undefined4 uStack_a4;
  Vec3 VStack_a0;
  BspTraceResult BStack_90;
  int iStack_60;
  int iStack_5c;
  UnitBounds UStack_58;
  int local_40;
  int local_3c;
  Vec3 VStack_38;
  Fixed local_24;
  Vec3 *local_20;
  Creature *local_1c;
  
  local_24 = radius;
  local_20 = target;
  local_1c = this;
  FixedVec3_Copy(&(this->navigationTarget).nX,&target->nX);
  FixedVec3_CopyCtor(&VStack_38,&(local_1c->base_PhysicUnit).base_VisUnit.base_GameUnit.position);
  Fixed_Copy(&VStack_38.nY,&local_20->nY);
  local_3c = FixedVec3_DistanceSquared(local_20,&VStack_38);
  if (-1 < local_3c) {
    local_40 = FixedMultiply(&local_24,&local_24);
    bVar1 = FixedLess(&local_3c,&local_40);
    if (bVar1) {
      FixedVec3_ZeroDuplicate(&(local_1c->base_PhysicUnit).velocity.nX);
      local_1c->nDestinationReached = 0;
      FixedVec3_Copy(&(local_1c->base_PhysicUnit).base_VisUnit.base_GameUnit.position.nX,
                     &VStack_38.nX);
      return true;
    }
  }
  ObjectBounds_CopyCtor
            (&UStack_58.minimum,
             &(local_1c->base_PhysicUnit).base_VisUnit.base_GameUnit.localBounds.minimum);
  Fixed_Set(&iStack_5c,0xe666);
  FixedAddAssign(&UStack_58.minimum.nY,&iStack_5c);
  Fixed_Set(&iStack_60,0xe666);
  Fixed_SubtractAssign(&UStack_58.maximum.nY,&iStack_60);
  Bsp_Trace(&BStack_90,(local_1c->base_PhysicUnit).pBsp,
            &(local_1c->base_PhysicUnit).base_VisUnit.base_GameUnit.position,local_20,&UStack_58);
  if (BStack_90.nStartSolid == 0) {
    FixedVec3_Subtract(&VStack_a0,local_20,
                       &(local_1c->base_PhysicUnit).base_VisUnit.base_GameUnit.position);
    FixedVec3_Copy(&(local_1c->base_PhysicUnit).velocity.nX,&VStack_a0.nX);
    Fixed_Set(&uStack_a4,0);
    Fixed_Copy(&(local_1c->base_PhysicUnit).velocity.nY,&uStack_a4);
    FixedVec3_Normalize(&(local_1c->base_PhysicUnit).velocity,&(local_1c->base_PhysicUnit).velocity)
    ;
    FixedVec3_ScaleAssign((uint *)&(local_1c->base_PhysicUnit).velocity,local_1c->navigationSpeed);
    return false;
  }
  FixedVec3_CopyCtor(&VStack_a0,local_20);
  FixedVec3_CopyCtor(&VStack_b8,&BStack_90.planeNormal);
  Fixed_Set(&local_cc,0x10000);
  FixedVec3_Scale(&VStack_c8,&VStack_b8,local_cc);
  FixedVec3_AddAssign(&VStack_a0.nX,&VStack_c8.nX);
  Bsp_Trace((BspTraceResult *)auStack_100,(local_1c->base_PhysicUnit).pBsp,
            &(local_1c->base_PhysicUnit).base_VisUnit.base_GameUnit.position,&VStack_a0,&UStack_58);
  BspTraceResult_Assign(&BStack_90,(BspTraceResult *)auStack_100);
  if (BStack_90.nStartSolid == 0) {
    FixedVec3_Subtract(&VStack_c8,local_20,
                       &(local_1c->base_PhysicUnit).base_VisUnit.base_GameUnit.position);
    FixedVec3_Copy(&(local_1c->base_PhysicUnit).velocity.nX,&VStack_c8.nX);
    Fixed_Set(&uStack_104,0);
    Fixed_Copy(&(local_1c->base_PhysicUnit).velocity.nY,&uStack_104);
    FixedVec3_Normalize(&(local_1c->base_PhysicUnit).velocity,&(local_1c->base_PhysicUnit).velocity)
    ;
    FixedVec3_ScaleAssign((uint *)&(local_1c->base_PhysicUnit).velocity,local_1c->navigationSpeed);
    return false;
  }
  ObjectBounds_CopyCtor((Vec3 *)auStack_100,&UStack_58.minimum);
                    // P12: form absolute -0x11999, then overwrite nearest-node minimum X/Z; do not
                    // add it to existing actor bounds.
  Fixed_Set(&uStack_108,0xfffee667);
  Fixed_Copy((undefined4 *)auStack_100,&uStack_108);
                    // P12: form absolute +0x11999, then overwrite nearest-node maximum X/Z; do not
                    // add it to existing actor bounds.
  Fixed_Set(&uStack_10c,0x11999);
  Fixed_Copy((undefined4 *)(auStack_100 + 0xc),&uStack_10c);
  Fixed_Set(&uStack_110,0xfffee667);
  Fixed_Copy((undefined4 *)(auStack_100 + 8),&uStack_110);
  Fixed_Set(&uStack_114,0x11999);
  Fixed_Copy((undefined4 *)(auStack_100 + 0x14),&uStack_114);
  local_118 = Bsp_FindNearestPathNode
                        ((local_1c->base_PhysicUnit).pBsp,
                         &(local_1c->base_PhysicUnit).base_VisUnit.base_GameUnit.position,&UStack_58
                         ,local_1c->pPreviousPathNode);
  local_11c = Bsp_FindNearestPathNode
                        ((local_1c->base_PhysicUnit).pBsp,local_20,(UnitBounds *)auStack_100,
                         (BspPathNode *)0x0);
  if ((local_118 == (BspPathNode *)0x0) || (local_11c == (BspPathNode *)0x0)) {
    FixedVec3_Subtract(&VStack_c8,local_20,
                       &(local_1c->base_PhysicUnit).base_VisUnit.base_GameUnit.position);
    FixedVec3_Copy(&(local_1c->base_PhysicUnit).velocity.nX,&VStack_c8.nX);
    Fixed_Set(&uStack_120,0);
    Fixed_Copy(&(local_1c->base_PhysicUnit).velocity.nY,&uStack_120);
    FixedVec3_Normalize(&(local_1c->base_PhysicUnit).velocity,&(local_1c->base_PhysicUnit).velocity)
    ;
    FixedVec3_ScaleAssign((uint *)&(local_1c->base_PhysicUnit).velocity,local_1c->navigationSpeed);
    return false;
  }
  if (local_1c->pCurrentPathNode != local_118) {
    local_1c->nReachedCurrentPathNode = 0;
    local_1c->pPreviousPathNode = local_1c->pCurrentPathNode;
    local_1c->pCurrentPathNode = local_118;
  }
  FixedVec3_CopyCtor(&VStack_c8,&local_118->position);
  Fixed_Set(&uStack_124,0);
  Fixed_Copy(&VStack_c8.nY,&uStack_124);
  FixedVec3_CopyCtor((Vec3 *)(auStack_100 + 0x18),
                     &(local_1c->base_PhysicUnit).base_VisUnit.base_GameUnit.position);
  Fixed_Set(&uStack_128,0);
  Fixed_Copy((undefined4 *)(auStack_100 + 0x1c),&uStack_128);
  local_12c = FixedVec3_DistanceSquared(&VStack_c8,(Vec3 *)(auStack_100 + 0x18));
  Fixed_Copy(&local_3c,&local_12c);
  if (-1 < local_3c) {
    Fixed_Set(&iStack_130,0x10000);
    bVar1 = FixedLess(&local_3c,&iStack_130);
    if (bVar1) {
      local_1c->nReachedCurrentPathNode = 1;
    }
  }
  if (local_118 == local_11c) {
    if (local_1c->nReachedCurrentPathNode == 0) {
      FixedVec3_Subtract((Vec3 *)(auStack_100 + 0x28),&local_118->position,
                         &(local_1c->base_PhysicUnit).base_VisUnit.base_GameUnit.position);
      FixedVec3_Copy(&(local_1c->base_PhysicUnit).velocity.nX,(undefined4 *)(auStack_100 + 0x28));
      Fixed_Set(&uStack_138,0);
      Fixed_Copy(&(local_1c->base_PhysicUnit).velocity.nY,&uStack_138);
      FixedVec3_Normalize(&(local_1c->base_PhysicUnit).velocity,
                          &(local_1c->base_PhysicUnit).velocity);
      FixedVec3_ScaleAssign((uint *)&(local_1c->base_PhysicUnit).velocity,local_1c->navigationSpeed)
      ;
    }
    else {
      FixedVec3_Subtract((Vec3 *)(auStack_100 + 0x28),local_20,
                         &(local_1c->base_PhysicUnit).base_VisUnit.base_GameUnit.position);
      FixedVec3_Copy(&(local_1c->base_PhysicUnit).velocity.nX,(undefined4 *)(auStack_100 + 0x28));
      Fixed_Set(&uStack_134,0);
      Fixed_Copy(&(local_1c->base_PhysicUnit).velocity.nY,&uStack_134);
      FixedVec3_Normalize(&(local_1c->base_PhysicUnit).velocity,
                          &(local_1c->base_PhysicUnit).velocity);
      FixedVec3_ScaleAssign((uint *)&(local_1c->base_PhysicUnit).velocity,local_1c->navigationSpeed)
      ;
    }
    return false;
  }
  local_139 = '\0';
  uStack_13c = 0;
  local_140 = local_118->pFirstPair;
  for (local_144 = (BspPathNode *)0x0; (int)local_144 < (int)(uint)local_118->wPairCount;
      local_144 = (BspPathNode *)((int)local_144 + 1)) {
    uStack_13c = local_140->wWeight + uStack_13c;
    if (local_11c->wIndex < uStack_13c) {
      local_139 = '\x01';
      break;
    }
    local_140 = local_140 + 1;
  }
  local_144 = (BspPathNode *)0x0;
  if ((local_139 != '\0') &&
     (local_144 = Bsp_GetPathNode((local_1c->base_PhysicUnit).pBsp,local_140->wNextNode),
     local_144 == (BspPathNode *)0x0)) {
    local_139 = '\0';
  }
  if (local_139 == '\0') {
    FixedVec3_Subtract((Vec3 *)(auStack_100 + 0x28),local_20,
                       &(local_1c->base_PhysicUnit).base_VisUnit.base_GameUnit.position);
    FixedVec3_Copy(&(local_1c->base_PhysicUnit).velocity.nX,(undefined4 *)(auStack_100 + 0x28));
    Fixed_Set(&uStack_148,0);
    Fixed_Copy(&(local_1c->base_PhysicUnit).velocity.nY,&uStack_148);
    FixedVec3_Normalize(&(local_1c->base_PhysicUnit).velocity,&(local_1c->base_PhysicUnit).velocity)
    ;
    FixedVec3_ScaleAssign((uint *)&(local_1c->base_PhysicUnit).velocity,local_1c->navigationSpeed);
    return false;
  }
  if (local_1c->pPreviousPathNode == local_144) {
    local_1c->pPreviousPathNode = (BspPathNode *)0x0;
  }
  FixedVec3_CopyCtor((Vec3 *)(auStack_100 + 0x28),&local_144->position);
  Bsp_Trace(&BStack_178,(local_1c->base_PhysicUnit).pBsp,
            &(local_1c->base_PhysicUnit).base_VisUnit.base_GameUnit.position,
            (Vec3 *)(auStack_100 + 0x28),&UStack_58);
  BspTraceResult_Assign(&BStack_90,&BStack_178);
  if ((BStack_90.nStartSolid != 0) && (local_1c->nReachedCurrentPathNode == 0)) {
    FixedVec3_Subtract(&BStack_178.endPosition,&local_118->position,
                       &(local_1c->base_PhysicUnit).base_VisUnit.base_GameUnit.position);
    FixedVec3_Copy(&(local_1c->base_PhysicUnit).velocity.nX,(undefined4 *)&BStack_178);
    Fixed_Set(&uStack_17c,0);
    Fixed_Copy(&(local_1c->base_PhysicUnit).velocity.nY,&uStack_17c);
    FixedVec3_Normalize(&(local_1c->base_PhysicUnit).velocity,&(local_1c->base_PhysicUnit).velocity)
    ;
    FixedVec3_ScaleAssign((uint *)&(local_1c->base_PhysicUnit).velocity,local_1c->navigationSpeed);
    return false;
  }
  FixedVec3_Subtract(&BStack_178.endPosition,(Vec3 *)(auStack_100 + 0x28),
                     &(local_1c->base_PhysicUnit).base_VisUnit.base_GameUnit.position);
  FixedVec3_Copy(&(local_1c->base_PhysicUnit).velocity.nX,(undefined4 *)&BStack_178);
  Fixed_Set(&uStack_180,0);
  Fixed_Copy(&(local_1c->base_PhysicUnit).velocity.nY,&uStack_180);
  bVar1 = false;
  local_184 = FixedAbs(&(local_1c->base_PhysicUnit).velocity.nX);
  Fixed_Set(&iStack_188,0x28f);
  bVar2 = FixedGreaterEqual(&local_184,&iStack_188);
  if (!bVar2) {
    local_18c = FixedAbs(&(local_1c->base_PhysicUnit).velocity.nY);
    Fixed_Set(&iStack_190,0x28f);
    bVar2 = FixedGreaterEqual(&local_18c,&iStack_190);
    if (!bVar2) {
      local_194 = FixedAbs(&(local_1c->base_PhysicUnit).velocity.nZ);
      Fixed_Set(&iStack_198,0x28f);
      bVar2 = FixedGreaterEqual(&local_194,&iStack_198);
      if (!bVar2) goto LAB_000777b8;
    }
  }
  bVar1 = true;
LAB_000777b8:
  if (bVar1) {
    FixedVec3_Normalize(&(local_1c->base_PhysicUnit).velocity,&(local_1c->base_PhysicUnit).velocity)
    ;
    FixedVec3_ScaleAssign((uint *)&(local_1c->base_PhysicUnit).velocity,local_1c->navigationSpeed);
  }
  return false;
}


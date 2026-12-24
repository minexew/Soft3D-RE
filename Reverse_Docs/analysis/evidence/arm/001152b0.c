// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x001152b0
// Existing name: ParseSaiAnimation
// Exact native signature: int __stdcall ParseSaiAnimation(Animation * this, void * data)
// Body: 0x001152b0..0x00115f2f
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00115184", "name": "LoadSaiResource"}]
// callees: [{"address": "00116bc0", "name": "AnimationKey_Ctor"}, {"address": "00116c2c", "name": "AnimationKey_CtorDuplicate"}, {"address": "00116bfc", "name": "AnimationTrack_Ctor"}, {"address": "001169cc", "name": "Animation_Reset"}, {"address": "00013860", "name": "FixedVec3_Zero"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "0002205c", "name": "ObjectBounds_Copy"}, {"address": "00139f4c", "name": "operator_new_array"}]
// refs: ["0x00008000", "0x00010000", "0x00010d60", "0x00010d98", "0x00013860", "0x0002205c", "0x00115348", "0x0011542c", "0x001154ec", "0x001154fc", "0x00115524", "0x001155c8", "0x001155d8", "0x00115604", "0x00115618", "0x001156c8", "0x001156d8", "0x00115704", "0x00115718", "0x00115810", "0x0011585c", "0x001158a8", "0x001158f4", "0x00115940", "0x0011598c", "0x001159d8", "0x00115a24", "0x00115a70", "0x00115b80", "0x00115b90", "0x00115c0c", "0x00115ca0", "0x00115cd0", "0x00115cd8", "0x00115cf4", "0x00115da4", "0x00115dd4", "0x00115ddc", "0x00115df8", "0x00115f04", "0x00115f1c", "0x00115f24", "0x001169cc", "0x00116bc0", "0x00116bfc", "0x00116c2c", "0x00139f4c"]


// Verified SAI animation parser.
// Reads start/end/flags, bounds records and duplicates a single bounds record. Track count/padding
// consume one word. Keyframes contain nine sign/magnitude rotations and three translations;
// optional morphs require targetCount==2. Reset frees arrays without clearing counts.

int ParseSaiAnimation(Animation *this,void *data)

{
  int *piVar1;
  int iVar2;
  Animation *pAVar3;
  SaiTrack *pSVar4;
  SaiKeyframe *pSVar5;
  SaiMorph *pSVar6;
  Vec3 *pVVar7;
  int iVar8;
  int local_bc;
  Vec3 *local_b8;
  Vec3 *local_a4;
  SaiMorph *local_a0;
  SaiMorph *local_98;
  int local_88;
  SaiKeyframe *local_84;
  SaiKeyframe *local_70;
  SaiTrack *local_6c;
  SaiTrack *local_64;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  ushort local_3e;
  Matrix4 *local_3c;
  int local_38;
  uint local_34;
  int *local_30;
  int *local_2c;
  int *local_28;
  ushort *local_24;
  int local_20;
  int local_1c;
  int *local_18;
  Animation *local_14;
  
  local_18 = data;
  local_14 = this;
  Animation_Reset((int)this);
  local_14->nStartTime = *local_18;
  local_14->nEndTime = local_18[1];
  local_34 = local_18[2];
  local_28 = local_18 + 3;
  local_14->dwBoundingVolumeCount = local_34 & 0xff;
  local_24 = (ushort *)local_28;
  for (local_1c = 0; piVar1 = local_28, local_1c < (int)local_14->dwBoundingVolumeCount;
      local_1c = local_1c + 1) {
    if (local_1c == 0) {
      local_28 = local_28 + 1;
      Fixed_Copy(local_14->aFirstBounds,piVar1);
      piVar1 = local_28;
      local_28 = local_28 + 1;
      Fixed_Copy(local_14->aFirstBounds + 1,piVar1);
      piVar1 = local_28;
      local_28 = local_28 + 1;
      Fixed_Copy(local_14->aFirstBounds + 2,piVar1);
      piVar1 = local_28;
      local_28 = local_28 + 1;
      Fixed_Copy(local_14->aFirstBounds + 3,piVar1);
      piVar1 = local_28;
      local_28 = local_28 + 1;
      Fixed_Copy(local_14->aFirstBounds + 4,piVar1);
      piVar1 = local_28;
      local_28 = local_28 + 1;
      Fixed_Copy(local_14->aFirstBounds + 5,piVar1);
    }
    else {
      local_28 = local_28 + 1;
      Fixed_Copy(local_14->aSecondBounds,piVar1);
      piVar1 = local_28;
      local_28 = local_28 + 1;
      Fixed_Copy(local_14->aSecondBounds + 1,piVar1);
      piVar1 = local_28;
      local_28 = local_28 + 1;
      Fixed_Copy(local_14->aSecondBounds + 2,piVar1);
      piVar1 = local_28;
      local_28 = local_28 + 1;
      Fixed_Copy(local_14->aSecondBounds + 3,piVar1);
      piVar1 = local_28;
      local_28 = local_28 + 1;
      Fixed_Copy(local_14->aSecondBounds + 4,piVar1);
      piVar1 = local_28;
      local_28 = local_28 + 1;
      Fixed_Copy(local_14->aSecondBounds + 5,piVar1);
    }
  }
  if (local_14->dwBoundingVolumeCount == 1) {
    ObjectBounds_Copy(local_14->aSecondBounds,local_14->aFirstBounds);
  }
  pAVar3 = local_14;
                    // Track count and padding are consumed as one little-endian 32-bit slot; low
                    // half is stored as signed track count.
  local_14->nTrackCount = (short)*local_28;
  local_24 = (ushort *)(local_28 + 1);
  local_70 = (SaiKeyframe *)(int)local_14->nTrackCount;
  pSVar4 = operator_new_array((int)local_70 * 8 + 8);
  local_64 = pSVar4;
  if (pSVar4 != (SaiTrack *)0x0) {
    local_64 = pSVar4 + 1;
    pSVar4->nKeyframeCount = 8;
    pSVar4->pKeyframes = local_70;
    local_6c = local_64;
    while (local_70 = (SaiKeyframe *)((int)local_70[-1].transform.aValues + 0x3f),
          local_70 != (SaiKeyframe *)0xffffffff) {
      AnimationKey_CtorDuplicate(&local_6c->nKeyframeCount);
      local_6c = local_6c + 1;
    }
  }
  pAVar3->pTracks = local_64;
  local_1c = 0;
  while( true ) {
    pAVar3 = local_14;
    iVar2 = local_1c;
    if (local_14->nTrackCount <= local_1c) break;
    local_88 = *(int *)local_24;
    local_24 = (ushort *)((int)local_24 + 4);
    local_14->pTracks[local_1c].nKeyframeCount = local_88;
    pSVar4 = local_14->pTracks;
    local_38 = local_88;
    pSVar5 = operator_new_array(local_88 * 0x44);
    if (pSVar5 != (SaiKeyframe *)0x0) {
      local_84 = pSVar5;
      while (local_88 = local_88 + -1, local_88 != -1) {
        AnimationTrack_Ctor((int)local_84);
        local_84 = local_84 + 1;
      }
    }
    pSVar4[iVar2].pKeyframes = pSVar5;
    for (local_20 = 0; local_20 < local_38; local_20 = local_20 + 1) {
      pSVar5 = local_14->pTracks[local_1c].pKeyframes;
      local_3c = &pSVar5[local_20].transform;
      local_14->pTracks[local_1c].pKeyframes[local_20].nTime = *(int *)local_24;
      local_3e = *(ushort *)((int)local_24 + 4);
      local_3c->aValues[0] = (uint)*(ushort *)((int)local_24 + 6);
      if ((local_3e & 1) != 0) {
        local_3c->aValues[0] = -local_3c->aValues[0];
      }
      pSVar5[local_20].transform.aValues[1] = (uint)*(ushort *)((int)local_24 + 8);
      if ((local_3e >> 1 & 1) != 0) {
        pSVar5[local_20].transform.aValues[1] = -pSVar5[local_20].transform.aValues[1];
      }
      pSVar5[local_20].transform.aValues[2] = (uint)*(ushort *)((int)local_24 + 10);
      if ((local_3e >> 2 & 1) != 0) {
        pSVar5[local_20].transform.aValues[2] = -pSVar5[local_20].transform.aValues[2];
      }
      pSVar5[local_20].transform.aValues[4] = (uint)*(ushort *)((int)local_24 + 0xc);
      if ((local_3e >> 3 & 1) != 0) {
        pSVar5[local_20].transform.aValues[4] = -pSVar5[local_20].transform.aValues[4];
      }
      pSVar5[local_20].transform.aValues[5] = (uint)*(ushort *)((int)local_24 + 0xe);
      if ((local_3e >> 4 & 1) != 0) {
        pSVar5[local_20].transform.aValues[5] = -pSVar5[local_20].transform.aValues[5];
      }
      pSVar5[local_20].transform.aValues[6] = (uint)*(ushort *)((int)local_24 + 0x10);
      if ((local_3e >> 5 & 1) != 0) {
        pSVar5[local_20].transform.aValues[6] = -pSVar5[local_20].transform.aValues[6];
      }
      pSVar5[local_20].transform.aValues[8] = (uint)*(ushort *)((int)local_24 + 0x12);
      if ((local_3e >> 6 & 1) != 0) {
        pSVar5[local_20].transform.aValues[8] = -pSVar5[local_20].transform.aValues[8];
      }
      pSVar5[local_20].transform.aValues[9] = (uint)*(ushort *)((int)local_24 + 0x14);
      if ((local_3e >> 7 & 1) != 0) {
        pSVar5[local_20].transform.aValues[9] = -pSVar5[local_20].transform.aValues[9];
      }
      pSVar5[local_20].transform.aValues[10] = (uint)*(ushort *)((int)local_24 + 0x16);
      local_2c = (int *)((int)local_24 + 0x18);
      if ((local_3e >> 8 & 1) != 0) {
        pSVar5[local_20].transform.aValues[10] = -pSVar5[local_20].transform.aValues[10];
      }
      local_28 = (int *)((int)local_24 + 0x1c);
      local_24 = (ushort *)((int)local_24 + 4);
      Fixed_Copy(pSVar5[local_20].transform.aValues + 0xc,local_2c);
      piVar1 = local_28;
      local_28 = local_28 + 1;
      Fixed_Copy(local_3c->aValues + 0xd,piVar1);
      piVar1 = local_28;
      local_28 = local_28 + 1;
      Fixed_Copy(local_3c->aValues + 0xe,piVar1);
      Fixed_Set(&uStack_44,0);
      Fixed_Copy(local_3c->aValues + 3,&uStack_44);
      Fixed_Set(&uStack_48,0);
      Fixed_Copy(local_3c->aValues + 7,&uStack_48);
      Fixed_Set(&uStack_4c,0);
      Fixed_Copy(local_3c->aValues + 0xb,&uStack_4c);
      Fixed_Set(&uStack_50,0x10000);
      Fixed_Copy(local_3c->aValues + 0xf,&uStack_50);
      local_24 = (ushort *)local_28;
    }
    local_1c = local_1c + 1;
  }
  if ((local_34 >> 8 & 1) != 0) {
    local_14->nMorphTargetCount = *local_24;
    if (local_14->nMorphTargetCount == 2) {
      local_14->nMorphCount = (int)*(short *)((int)local_24 + 2);
      local_30 = (int *)((int)local_24 + 4);
      local_a4 = (Vec3 *)local_14->nMorphCount;
      pSVar6 = operator_new_array((int)local_a4 * 8 + 8);
      local_98 = pSVar6;
      if (pSVar6 != (SaiMorph *)0x0) {
        local_98 = pSVar6 + 1;
        pSVar6->nTime = 8;
        pSVar6->pTargets = local_a4;
        local_a0 = local_98;
        while (local_a4 = (Vec3 *)((int)&local_a4[-1].nZ + 3), local_a4 != (Vec3 *)0xffffffff) {
          AnimationKey_Ctor(&local_a0->nTime);
          local_a0 = local_a0 + 1;
        }
      }
      pAVar3->pMorphs = local_98;
      local_24 = (ushort *)local_30;
      for (local_20 = 0; iVar2 = local_20, local_20 < local_14->nMorphCount; local_20 = local_20 + 1
          ) {
        iVar8 = *(int *)local_24;
        local_24 = (ushort *)((int)local_24 + 4);
        local_14->pMorphs[local_20].nTime = iVar8;
        pSVar6 = local_14->pMorphs;
        local_bc = (int)local_14->nMorphTargetCount;
        pVVar7 = operator_new_array(local_bc * 0xc);
        if (pVVar7 != (Vec3 *)0x0) {
          local_b8 = pVVar7;
          while (local_bc = local_bc + -1, local_bc != -1) {
            FixedVec3_Zero(&local_b8->nX);
            local_b8 = local_b8 + 1;
          }
        }
        pSVar6[iVar2].pTargets = pVVar7;
        local_28 = (int *)local_24;
        for (local_3c = (Matrix4 *)0x0; piVar1 = local_28,
            (int)local_3c < (int)local_14->nMorphTargetCount;
            local_3c = (Matrix4 *)((int)local_3c->aValues + 1)) {
          local_28 = local_28 + 1;
          Fixed_Copy(&local_14->pMorphs[local_20].pTargets[(int)local_3c].nX,piVar1);
          piVar1 = local_28;
          local_28 = local_28 + 1;
          Fixed_Copy(&local_14->pMorphs[local_20].pTargets[(int)local_3c].nY,piVar1);
          piVar1 = local_28;
          local_28 = local_28 + 1;
          Fixed_Copy(&local_14->pMorphs[local_20].pTargets[(int)local_3c].nZ,piVar1);
        }
        local_24 = (ushort *)local_28;
      }
    }
    else {
      local_14->nMorphTargetCount = 0;
    }
  }
  return 0;
}


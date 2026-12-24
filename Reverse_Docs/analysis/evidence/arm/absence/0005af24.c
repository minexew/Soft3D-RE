// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0005af24
// Existing name: GameUIDlg_RenderMap
// Exact native signature: void __stdcall GameUIDlg_RenderMap(GameUIDlgLayout * this)
// Body: 0x0005af24..0x0005cf23
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000566cc", "name": "GameUIDlg_Update"}]
// callees: [{"address": "00053a84", "name": "ControlMap_IsActionDown"}, {"address": "000f308c", "name": "Engine_SetPrepareEnabled"}, {"address": "00061bcc", "name": "FixedArcCosine"}, {"address": "0001deac", "name": "FixedDivide"}, {"address": "0001151c", "name": "FixedGreater"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "00061ca0", "name": "FixedVec2_Dot"}, {"address": "00061bf8", "name": "FixedVec2_Length"}, {"address": "00061a8c", "name": "FixedVec2_Zero"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "0005fda0", "name": "GameUIDlg_ProjectMapPosition"}, {"address": "00031ee8", "name": "GetTextureHeight"}, {"address": "00031f10", "name": "GetTextureWidth"}, {"address": "000ef494", "name": "Input_IsKeyClick"}, {"address": "0001dda4", "name": "PackRgb565"}, {"address": "000e4e78", "name": "ResManager_GetResource"}, {"address": "000e549c", "name": "ResManager_ReleaseResource"}, {"address": "000da81c", "name": "S3dPoint_Ctor"}, {"address": "000d49c8", "name": "ScreenBlitter_BlitUnscaled"}, {"address": "000d51bc", "name": "ScreenBlitter_FillRect"}, {"address": "00050fd0", "name": "ScreenBlitter_SetBlendMode"}, {"address": "00050ffc", "name": "ScreenBlitter_SetSecondaryTexture"}, {"address": "00031f38", "name": "ScreenBlitter_SetTexture"}, {"address": "000dffcc", "name": "StringManager_DrawStringAtPointByIndex"}, {"address": "000111b0", "name": "VisUnit_GetForward"}]
// refs: ["0x00000000<0x00140284<0x00140286<0x00140288<0x0014028a", "0x00010400", "0x000106f0", "0x00010d60", "0x00010d98", "0x00011158", "0x000111b0", "0x0001151c", "0x0001dda4", "0x0001deac", "0x00031ee8", "0x00031f10", "0x00031f38", "0x00050fd0", "0x00050ffc", "0x00053a84", "0x0005afb8", "0x0005b23c", "0x0005b27c", "0x0005b2d4", "0x0005b324", "0x0005b36c", "0x0005b39c", "0x0005b3cc", "0x0005b400", "0x0005b434", "0x0005b468", "0x0005b494", "0x0005b688", "0x0005b6b8", "0x0005b6e8", "0x0005b718", "0x0005b734", "0x0005b750", "0x0005b7a4", "0x0005b7fc", "0x0005b960", "0x0005bb84", "0x0005bbe4", "0x0005bc50", "0x0005bc8c", "0x0005bcc8", "0x0005bd04", "0x0005bd40", "0x0005bd7c", "0x0005bdb8", "0x0005bdf4", "0x0005be30", "0x0005be6c", "0x0005bea8", "0x0005bee4", "0x0005bf04", "0x0005bf40", "0x0005bf7c", "0x0005bf80", "0x0005bf84", "0x0005bf88", "0x0005bf8c", "0x0005bf90", "0x0005bf94", "0x0005bf98", "0x0005bf9c", "0x0005bfa0", "0x0005bfa4", "0x0005bfa8", "0x0005bfac", "0x0005bfb0", "0x0005bfb4", "0x0005bfec", "0x0005c05c", "0x0005c078", "0x0005c0c4", "0x0005c0e0", "0x0005c120", "0x0005c180", "0x0005c1c8", "0x0005c230", "0x0005c430", "0x0005c5e8", "0x0005c5f8", "0x0005c680", "0x0005c6d8", "0x0005c728", "0x0005c754", "0x0005c854", "0x0005c864", "0x0005c86c", "0x0005c96c", "0x0005c97c", "0x0005c9d0", "0x0005ca10", "0x0005cb28", "0x0005cc84", "0x0005ccb4", "0x0005cce4", "0x0005cd14", "0x0005cd40", "0x0005cd84", "0x0005cdb8", "0x0005cdc4", "0x0005ce3c", "0x0005ce8c", "0x0005cf1c", "0x0005fda0", "0x00061a8c", "0x00061bcc", "0x00061bf8", "0x00061ca0", "0x000d0000<0x0014028c", "0x000d49c8", "0x000d51bc", "0x000da81c", "0x000dffcc", "0x000e4e78", "0x000e549c", "0x000ef494", "0x000f308c", "0x0013f050<0x0005bf80", "0x0013f314<0x0005bf9c", "0x0013f3b4<0x0005bf7c", "0x0013f3c0<0x0005bf84", "0x0013f3d4<0x0005bf88", "0x0013f3e4<0x0005bf8c", "0x0013f3f4<0x0005bf90", "0x0013f404<0x0005bf94", "0x0013f410<0x0005bf98", "0x0013f41c<0x0005bfa0", "0x00140284<0x0005bfac", "0x00140286", "0x00140288", "0x0014028a", "0x0014028c"]


// Scoped map-direction verification: direction vectors at GameUI+0x4e4 are eight
// Vec2(sin(angle),cos(angle)) values, angle 0..7*0x400. Map 1061 alone builds
// flat=(forward.z,forward.x); all other maps use (forward.x,forward.z).
// Dot/(flatLength*directionLength), approximate FixedArcCosine, accept first angle<=0x1ff; default
// direction 0. Other renderer branches are outside this scoped plate.

void GameUIDlg_RenderMap(GameUIDlgLayout *this)

{
  int *piVar1;
  int *piVar2;
  GameUIDlgLayout *pGVar3;
  GameUIDlgLayout *pGVar4;
  bool bVar5;
  short sVar6;
  void *pvVar7;
  int iVar8;
  int iVar9;
  Vec3 *pVVar10;
  int iVar11;
  int iStack_cc;
  int iStack_c8;
  int local_c4;
  int local_c0;
  int local_bc;
  int local_b8;
  int local_b4;
  int local_b0;
  int local_ac;
  int local_a8;
  int local_a4;
  int local_a0;
  int local_9c;
  int local_98;
  int local_94;
  int local_90;
  int local_8c;
  int local_88;
  int local_84;
  int32_t local_80;
  int32_t local_7c;
  int local_78;
  int local_74;
  int local_70;
  int iStack_6c;
  char local_65;
  int iStack_64;
  char local_5d;
  void *local_5c;
  int local_58;
  int local_54;
  int32_t local_50;
  int local_4c;
  S3dPoint local_48;
  Vec2 VStack_40;
  S3dPoint local_38;
  int local_30;
  int local_2c;
  void *local_28;
  void *local_24;
  int *local_20;
  GameUIDlgLayout *local_1c;
  
  local_20 = *(int **)((int)this->pGameEngine + 0x98);
  local_24 = *(void **)((int)this->pScene + 0x760);
  local_28 = *(void **)((int)this->pScene + 0x75c);
  local_1c = this;
  if (*(int *)((int)this->pScene + 0x38) == 6) {
                    // On day 6, maps 2008 and 6006 take the unavailable-map path (black mode-4
                    // fill, string 29 and help textures). Map 2008 remains available on other days.
    if ((*(int *)((int)this->pScene + 0x3c) == 0x7d8) ||
       (*(int *)((int)this->pScene + 0x3c) == 0x1776)) {
      Engine_SetPrepareEnabled(this->pGameEngine,1);
      local_38.x = 0;
      local_38.y = 0;
      local_30 = *local_20;
      local_2c = local_20[1];
      PackRgb565((byte *)&VStack_40,0,0,0);
      ScreenBlitter_FillRect(local_20,&VStack_40,4,&local_38.x,0x6fff0000);
      S3dPoint_Ctor(&local_48);
      local_48.x = *local_20 >> 1;
      local_48.y = local_20[1] >> 1;
      PackRgb565((byte *)&local_50,0xff,0xff,0xff);
      StringManager_DrawStringAtPointByIndex
                (*(StringManager **)((int)local_1c->pGameEngine + 0xca3c),0x1d,(ushort)local_50,0x44
                 ,&local_48);
      ScreenBlitter_SetTexture((int)local_20,(int)local_1c->pHintBarTexture + 300);
      piVar1 = local_20;
      iVar8 = GetTextureHeight((void *)((int)local_1c->pHintBarTexture + 300));
      ScreenBlitter_BlitUnscaled(local_20,0,piVar1[1] - iVar8,(int32_t *)0x0);
      ScreenBlitter_SetTexture((int)local_20,(int)local_1c->pHintRightTexture + 300);
      piVar1 = local_20;
      iVar8 = GetTextureWidth((void *)((int)local_1c->pHintRightTexture + 300));
      piVar2 = local_20;
      iVar11 = *piVar1;
      iVar9 = GetTextureHeight((void *)((int)local_1c->pHintRightTexture + 300));
      ScreenBlitter_BlitUnscaled
                (local_20,(iVar11 - iVar8) + -2,(piVar2[1] - iVar9) + -2,(int32_t *)0x0);
      local_1c->pMapTexture = (void *)0x0;
    }
    else {
      pvVar7 = ResManager_GetResource
                         (this->pResourceManager,3,3,(wchar16 *)PTR_u_day6_0005bf7c,
                          (wchar16 *)PTR_u___ui__0005bf9c);
      this->pMapTexture = pvVar7;
      ScreenBlitter_SetTexture((int)local_20,(int)local_1c->pMapTexture + 300);
      ScreenBlitter_BlitUnscaled
                (local_20,-local_1c->nMapOffsetX,-local_1c->nMapOffsetY,(int32_t *)0x0);
      if (local_1c->nItemActionOrMapBlinkDirection == 0) {
        local_1c->nCombineSourceOrMapBlinkFrame = local_1c->nCombineSourceOrMapBlinkFrame + -1;
        if (local_1c->nCombineSourceOrMapBlinkFrame < 1) {
          local_1c->nItemActionOrMapBlinkDirection =
               (uint)(local_1c->nItemActionOrMapBlinkDirection == 0);
        }
      }
      else {
        local_1c->nCombineSourceOrMapBlinkFrame = local_1c->nCombineSourceOrMapBlinkFrame + 1;
        if (10 < local_1c->nCombineSourceOrMapBlinkFrame) {
          local_1c->nItemActionOrMapBlinkDirection =
               (uint)(local_1c->nItemActionOrMapBlinkDirection == 0);
        }
      }
      if (((*(int *)((int)local_1c->pScene + 0x3c) == 0x1771) ||
          (*(int *)((int)local_1c->pScene + 0x3c) == 0x1772)) ||
         (*(int *)((int)local_1c->pScene + 0x3c) == 0x1773)) {
        local_54 = 0x3c;
        local_58 = 0xf0;
      }
      else if ((*(int *)((int)local_1c->pScene + 0x3c) == 0x1774) ||
              (*(int *)((int)local_1c->pScene + 0x3c) == 0x1775)) {
        local_54 = 0x32;
        local_58 = 0xb4;
      }
      else if (*(int *)((int)local_1c->pScene + 0x3c) == 0x1777) {
        local_54 = 0x244;
        local_58 = 0x10e;
      }
      else if (*(int *)((int)local_1c->pScene + 0x3c) == 0x1778) {
        local_54 = 0x78;
        local_58 = 0xf2;
      }
      else if (*(int *)((int)local_1c->pScene + 0x3c) == 0x17d5) {
        local_54 = 0x5c;
        local_58 = 0xd4;
      }
      else if (*(int *)((int)local_1c->pScene + 0x3c) == 0x17d6) {
        local_54 = 0xb9;
        local_58 = 0x175;
      }
      else if (*(int *)((int)local_1c->pScene + 0x3c) == 0x17d7) {
        local_54 = 0x13e;
        local_58 = 0xd2;
      }
      else if (*(int *)((int)local_1c->pScene + 0x3c) == 0x17d8) {
        local_54 = 500;
        local_58 = 0x10a;
      }
      else if (*(int *)((int)local_1c->pScene + 0x3c) == 0x17db) {
        local_54 = 500;
        local_58 = 0x4b;
      }
      iVar8 = GetTextureWidth((void *)((int)local_1c->pHereTexture + 300));
      local_48.y = (int)((ulonglong)((longlong)DAT_0005bfb0 * (longlong)iVar8) >> 0x20) -
                   (iVar8 >> 0x1f);
      iVar8 = local_1c->nCombineSourceOrMapBlinkFrame >> 2;
      local_50 = (iVar8 + ((int)((ulonglong)((longlong)DAT_0005bfb0 * (longlong)iVar8) >> 0x20) -
                          (local_1c->nCombineSourceOrMapBlinkFrame >> 0x1f)) * -3) * local_48.y;
      local_48.x = local_50 + local_48.y;
      local_4c = 0;
      local_5c = (void *)(local_48.y >> 1);
      ScreenBlitter_SetTexture((int)local_20,(int)local_1c->pHereTexture + 300);
      ScreenBlitter_SetSecondaryTexture
                ((int)local_20,(void *)((int)local_1c->pHereAlphaTexture + 300));
      ScreenBlitter_BlitUnscaled
                (local_20,(local_54 - local_1c->nMapOffsetX) - (int)local_5c,
                 (local_58 - local_1c->nMapOffsetY) - (int)local_5c,&local_50);
      ScreenBlitter_SetSecondaryTexture((int)local_20,(void *)0x0);
      ScreenBlitter_SetTexture((int)local_20,(int)local_1c->pHintBarTexture + 300);
      piVar1 = local_20;
      iVar8 = GetTextureHeight((void *)((int)local_1c->pHintBarTexture + 300));
      ScreenBlitter_BlitUnscaled(local_20,0,piVar1[1] - iVar8,(int32_t *)0x0);
      ScreenBlitter_SetTexture((int)local_20,(int)local_1c->pHintLeftTexture + 300);
      piVar1 = local_20;
      iVar8 = GetTextureWidth((void *)((int)local_1c->pHintLeftTexture + 300));
      piVar2 = local_20;
      iVar11 = *piVar1;
      iVar9 = GetTextureHeight((void *)((int)local_1c->pHintLeftTexture + 300));
      ScreenBlitter_BlitUnscaled
                (local_20,(iVar11 - iVar8) + -2,(piVar2[1] - iVar9) + -2,(int32_t *)0x0);
      iVar8 = ControlMap_IsActionDown(local_24,3,true,false);
      if (iVar8 != 0) {
        local_1c->nMapOffsetX = local_1c->nMapOffsetX + -10;
      }
      iVar8 = ControlMap_IsActionDown(local_24,4,true,false);
      if (iVar8 != 0) {
        local_1c->nMapOffsetX = local_1c->nMapOffsetX + 10;
      }
      iVar8 = ControlMap_IsActionDown(local_24,1,true,false);
      if (iVar8 != 0) {
        local_1c->nMapOffsetY = local_1c->nMapOffsetY + -10;
      }
      iVar8 = ControlMap_IsActionDown(local_24,2,true,false);
      pGVar3 = local_1c;
      if (iVar8 != 0) {
        local_1c->nMapOffsetY = local_1c->nMapOffsetY + 10;
      }
      if (local_1c->nMapOffsetX < 0) {
        local_1c->nMapOffsetX = 0;
      }
      if (local_1c->nMapOffsetY < 0) {
        local_1c->nMapOffsetY = 0;
      }
      iVar8 = GetTextureWidth((void *)((int)local_1c->pMapTexture + 300));
      pGVar4 = local_1c;
      if (iVar8 - *(int *)(local_1c->pad_1 + 3) <= pGVar3->nMapOffsetX) {
        iVar8 = GetTextureWidth((void *)((int)local_1c->pMapTexture + 300));
        pGVar4->nMapOffsetX = (iVar8 - *(int *)(local_1c->pad_1 + 3)) + -1;
      }
      pGVar3 = local_1c;
      iVar8 = GetTextureHeight((void *)((int)local_1c->pMapTexture + 300));
      pGVar4 = local_1c;
      if (iVar8 - *(int *)(local_1c->pad_1 + 7) <= pGVar3->nMapOffsetY) {
        iVar8 = GetTextureHeight((void *)((int)local_1c->pMapTexture + 300));
        pGVar4->nMapOffsetY = (iVar8 - *(int *)(local_1c->pad_1 + 7)) + -1;
      }
    }
  }
  else if ((((((*(int *)((int)this->pScene + 0x3c) == 0x65) ||
              (*(int *)((int)this->pScene + 0x3c) == 0x41a)) ||
             (*(int *)((int)this->pScene + 0x3c) == 0x41b)) ||
            (((*(int *)((int)this->pScene + 0x3c) == 0xc9 ||
              (*(int *)((int)this->pScene + 0x3c) == 0xbec)) ||
             ((*(int *)((int)this->pScene + 0x3c) == 0x80e ||
              ((*(int *)((int)this->pScene + 0x3c) == 0x812 ||
               (*(int *)((int)this->pScene + 0x3c) == 0x7e4)))))))) ||
           (*(int *)((int)this->pScene + 0x3c) == 0x7e3)) ||
          ((((*(int *)((int)this->pScene + 0x3c) == 0x7d6 ||
             (*(int *)((int)this->pScene + 0x3c) == 0x3ff)) ||
            (*(int *)((int)this->pScene + 0x3c) == 0x400)) ||
           (iVar8 = *(int *)((int)this->pScene + 0x3c),
           (int)((longlong)iVar8 * (longlong)DAT_0005bfa4 >> 0x26) - (iVar8 >> 0x1f) == 5)))) {
    Engine_SetPrepareEnabled(this->pGameEngine,1);
    local_50 = 0;
    local_4c = 0;
    local_48.x = *local_20;
    local_48.y = local_20[1];
    PackRgb565((byte *)&VStack_40,0,0,0);
                    // Unavailable maps fill the full screen using black with blend mode 4 (50%
                    // RGB565 average) and initial high state 0x6fff0000. This is
                    // ScreenBlitter_FillRect, not a renderer clear.
    ScreenBlitter_FillRect(local_20,&VStack_40,4,&local_50,0x6fff0000);
    S3dPoint_Ctor(&local_38);
    local_38.x = *local_20 >> 1;
    local_38.y = local_20[1] >> 1;
    PackRgb565((byte *)&local_30,0xff,0xff,0xff);
    StringManager_DrawStringAtPointByIndex
              (*(StringManager **)((int)local_1c->pGameEngine + 0xca3c),0x1d,(ushort)local_30,0x44,
               &local_38);
    ScreenBlitter_SetTexture((int)local_20,(int)local_1c->pHintBarTexture + 300);
    piVar1 = local_20;
    iVar8 = GetTextureHeight((void *)((int)local_1c->pHintBarTexture + 300));
    ScreenBlitter_BlitUnscaled(local_20,0,piVar1[1] - iVar8,(int32_t *)0x0);
    ScreenBlitter_SetTexture((int)local_20,(int)local_1c->pHintRightTexture + 300);
    piVar1 = local_20;
    iVar8 = GetTextureWidth((void *)((int)local_1c->pHintRightTexture + 300));
    piVar2 = local_20;
    iVar11 = *piVar1;
    iVar9 = GetTextureHeight((void *)((int)local_1c->pHintRightTexture + 300));
    ScreenBlitter_BlitUnscaled
              (local_20,(iVar11 - iVar8) + -2,(piVar2[1] - iVar9) + -2,(int32_t *)0x0);
    local_1c->pMapTexture = (void *)0x0;
  }
  else {
    local_5d = '\0';
    if (*(int *)((int)this->pScene + 0x3c) == 0x406) {
      Fixed_Set(&iStack_64,0xfff60000);
      bVar5 = FixedGreater((int *)(*(int *)local_1c->pad_384 + 0x10),&iStack_64);
      if (bVar5) {
        local_5d = '\x01';
      }
    }
    local_65 = '\0';
    if (*(int *)((int)local_1c->pScene + 0x3c) == 0x41c) {
      Fixed_Set(&iStack_6c,0xfff60000);
      bVar5 = FixedGreater((int *)(*(int *)local_1c->pad_384 + 0x10),&iStack_6c);
      if (bVar5) {
        local_65 = '\x01';
      }
    }
    pGVar3 = local_1c;
    if (*(int *)((int)local_1c->pScene + 0x38) == 5) {
      if (*(int *)((int)local_1c->pGameEngine + 0x106f0) == 2) {
        if (local_1c->nMapFloor == 0) {
          pvVar7 = ResManager_GetResource
                             (local_1c->pResourceManager,3,3,(wchar16 *)PTR_u__1f_day5_0005bf84,
                              (wchar16 *)PTR_u___uien__0005bf80);
          pGVar3->pMapTexture = pvVar7;
        }
        else if (local_1c->nMapFloor == 1) {
          pvVar7 = ResManager_GetResource
                             (local_1c->pResourceManager,3,3,(wchar16 *)PTR_u_1f_day5_0005bf88,
                              (wchar16 *)PTR_u___uien__0005bf80);
          pGVar3->pMapTexture = pvVar7;
        }
        else if (local_1c->nMapFloor == 2) {
          pvVar7 = ResManager_GetResource
                             (local_1c->pResourceManager,3,3,(wchar16 *)PTR_u_2f_day5_0005bf8c,
                              (wchar16 *)PTR_u___uien__0005bf80);
          pGVar3->pMapTexture = pvVar7;
        }
        else if (local_1c->nMapFloor == 3) {
          pvVar7 = ResManager_GetResource
                             (local_1c->pResourceManager,3,3,(wchar16 *)PTR_u_3f_day5_0005bf90,
                              (wchar16 *)PTR_u___uien__0005bf80);
          pGVar3->pMapTexture = pvVar7;
        }
      }
      else if (local_1c->nMapFloor == 0) {
        pvVar7 = ResManager_GetResource
                           (local_1c->pResourceManager,3,3,(wchar16 *)PTR_u__1f_day5_0005bf84,
                            (wchar16 *)PTR_u___ui__0005bf9c);
        pGVar3->pMapTexture = pvVar7;
      }
      else if (local_1c->nMapFloor == 1) {
        pvVar7 = ResManager_GetResource
                           (local_1c->pResourceManager,3,3,(wchar16 *)PTR_u_1f_day5_0005bf88,
                            (wchar16 *)PTR_u___ui__0005bf9c);
        pGVar3->pMapTexture = pvVar7;
      }
      else if (local_1c->nMapFloor == 2) {
        pvVar7 = ResManager_GetResource
                           (local_1c->pResourceManager,3,3,(wchar16 *)PTR_u_2f_day5_0005bf8c,
                            (wchar16 *)PTR_u___ui__0005bf9c);
        pGVar3->pMapTexture = pvVar7;
      }
      else if (local_1c->nMapFloor == 3) {
        pvVar7 = ResManager_GetResource
                           (local_1c->pResourceManager,3,3,(wchar16 *)PTR_u_3f_day5_0005bf90,
                            (wchar16 *)PTR_u___ui__0005bf9c);
        pGVar3->pMapTexture = pvVar7;
      }
    }
    else if (*(int *)((int)local_1c->pGameEngine + 0x106f0) == 2) {
      if (local_1c->nMapFloor == 0) {
        local_1c->pMapTexture = (void *)0x0;
      }
      else if (local_1c->nMapFloor == 1) {
        pvVar7 = ResManager_GetResource
                           (local_1c->pResourceManager,3,3,(wchar16 *)PTR_u_1f_00_0005bf94,
                            (wchar16 *)PTR_u___uien__0005bf80);
        pGVar3->pMapTexture = pvVar7;
      }
      else if (local_1c->nMapFloor == 2) {
        pvVar7 = ResManager_GetResource
                           (local_1c->pResourceManager,3,3,(wchar16 *)PTR_u_2f_00_0005bf98,
                            (wchar16 *)PTR_u___uien__0005bf80);
        pGVar3->pMapTexture = pvVar7;
      }
      else if (local_1c->nMapFloor == 3) {
        pvVar7 = ResManager_GetResource
                           (local_1c->pResourceManager,3,3,(wchar16 *)PTR_u_3f_00_0005bfa0,
                            (wchar16 *)PTR_u___uien__0005bf80);
        pGVar3->pMapTexture = pvVar7;
      }
    }
    else if (local_1c->nMapFloor == 0) {
      local_1c->pMapTexture = (void *)0x0;
    }
    else if (local_1c->nMapFloor == 1) {
      pvVar7 = ResManager_GetResource
                         (local_1c->pResourceManager,3,3,(wchar16 *)PTR_u_1f_00_0005bf94,
                          (wchar16 *)PTR_u___ui__0005bf9c);
      pGVar3->pMapTexture = pvVar7;
    }
    else if (local_1c->nMapFloor == 2) {
      pvVar7 = ResManager_GetResource
                         (local_1c->pResourceManager,3,3,(wchar16 *)PTR_u_2f_00_0005bf98,
                          (wchar16 *)PTR_u___ui__0005bf9c);
      pGVar3->pMapTexture = pvVar7;
    }
    else if (local_1c->nMapFloor == 3) {
      pvVar7 = ResManager_GetResource
                         (local_1c->pResourceManager,3,3,(wchar16 *)PTR_u_3f_00_0005bfa0,
                          (wchar16 *)PTR_u___ui__0005bf9c);
      pGVar3->pMapTexture = pvVar7;
    }
    local_5c = (void *)((int)local_1c->pMapTexture + 300);
    local_58 = (int)local_1c->apFloorTextures[local_1c->nMapFloor] + 300;
    local_54 = GetTextureWidth(local_5c);
    local_54 = local_54 - *local_20;
    if (local_54 < local_1c->nMapOffsetX) {
      local_1c->nMapOffsetX = local_54;
    }
    if (local_1c->nMapOffsetX < 0) {
      local_1c->nMapOffsetX = 0;
    }
    iVar8 = GetTextureHeight(local_5c);
    iVar9 = local_20[1];
    local_70 = GetTextureHeight((void *)((int)local_1c->pHintBarTexture + 300));
    local_70 = (iVar8 - iVar9) + local_70;
    if (local_70 < local_1c->nMapOffsetY) {
      local_1c->nMapOffsetY = local_70;
    }
    if (local_1c->nMapOffsetY < 0) {
      local_1c->nMapOffsetY = 0;
    }
    iVar8 = *(int *)((int)local_1c->pScene + 0x3c);
    local_74 = (int)((longlong)iVar8 * (longlong)DAT_0005bfa4 >> 0x26) - (iVar8 >> 0x1f);
                    // The upstairs special-map flags force currentFloor=2 for both player-marker
                    // visibility and Accept recentering. The marker condition is not an
                    // unconditional floor-2 special case.
    if ((local_5d != '\0') || (local_65 != '\0')) {
      local_74 = 2;
    }
    iVar8 = *(int *)((int)local_1c->pScene + 0x3c);
    local_78 = iVar8 + ((int)((longlong)iVar8 * (longlong)DAT_0005bfa8 >> 0x25) - (iVar8 >> 0x1f)) *
                       -100 + -1;
    if (local_65 != '\0') {
      local_78 = 0x30;
    }
    ScreenBlitter_SetTexture((int)local_20,(int)local_5c);
    ScreenBlitter_BlitUnscaled
              (local_20,-local_1c->nMapOffsetX,-local_1c->nMapOffsetY,(int32_t *)0x0);
    local_88 = 0;
    for (local_8c = 0; local_8c < 0x100; local_8c = local_8c + 1) {
      if ((*(short *)(PTR_g_sGameUIMapMarkerRecords_0005bfac + local_8c * 10) != 0) ||
         (*(short *)(PTR_g_sGameUIMapMarkerRecords_0005bfac + local_8c * 10 + 2) != 0)) {
                    // When Scene day==5, the special marker branch requires marker.floor==current
                    // floor AND marker.day==5 AND doorState>0. Day 6 takes the ordinary branch,
                    // which has no marker.day filter.
        if (*(int *)((int)local_1c->pScene + 0x38) == 5) {
          if ((((int)*(short *)(PTR_g_sGameUIMapMarkerRecords_0005bfac + local_8c * 10 + 4) ==
                local_1c->nMapFloor) &&
              (*(short *)(PTR_g_sGameUIMapMarkerRecords_0005bfac + local_8c * 10 + 6) == 5)) &&
             (0 < *(int *)(local_8c * 4 + local_1c->aMapDirectionVectors[8] + 0x2500c))) {
            local_88 = local_1c->aMapDirectionVectors
                       [*(short *)(PTR_g_sGameUIMapMarkerRecords_0005bfac + local_8c * 10 + 8) + 1];
            iVar8 = GetTextureWidth((void *)(local_88 + 300));
            local_84 = (int)((ulonglong)((longlong)DAT_0005bfb0 * (longlong)iVar8) >> 0x20) -
                       (iVar8 >> 0x1f);
            local_50 = (*(int *)(local_8c * 4 + local_1c->aMapDirectionVectors[8] + 0x2500c) + -1) *
                       local_84;
            local_48.x = local_50 + local_84;
            local_4c = 0;
            local_48.y = GetTextureHeight((void *)(local_88 + 300));
            local_7c = (int)*(short *)(PTR_g_sGameUIMapMarkerRecords_0005bfac + local_8c * 10) -
                       local_1c->nMapOffsetX;
            local_80 = (int)*(short *)(PTR_g_sGameUIMapMarkerRecords_0005bfac + local_8c * 10 + 2) -
                       local_1c->nMapOffsetY;
            ScreenBlitter_SetTexture((int)local_20,local_88 + 300);
            ScreenBlitter_BlitUnscaled(local_20,local_7c,local_80,&local_50);
          }
        }
        else if (((int)*(short *)(PTR_g_sGameUIMapMarkerRecords_0005bfac + local_8c * 10 + 4) ==
                  local_1c->nMapFloor) &&
                (0 < *(int *)(local_8c * 4 + local_1c->aMapDirectionVectors[8] + 0x2500c))) {
          local_88 = local_1c->aMapDirectionVectors
                     [*(short *)(PTR_g_sGameUIMapMarkerRecords_0005bfac + local_8c * 10 + 8) + 1];
          iVar8 = GetTextureWidth((void *)(local_88 + 300));
          local_84 = (int)((ulonglong)((longlong)DAT_0005bfb0 * (longlong)iVar8) >> 0x20) -
                     (iVar8 >> 0x1f);
          local_50 = (*(int *)(local_8c * 4 + local_1c->aMapDirectionVectors[8] + 0x2500c) + -1) *
                     local_84;
          local_48.x = local_50 + local_84;
          local_4c = 0;
          local_48.y = GetTextureHeight((void *)(local_88 + 300));
          local_7c = (int)*(short *)(PTR_g_sGameUIMapMarkerRecords_0005bfac + local_8c * 10) -
                     local_1c->nMapOffsetX;
          local_80 = (int)*(short *)(PTR_g_sGameUIMapMarkerRecords_0005bfac + local_8c * 10 + 2) -
                     local_1c->nMapOffsetY;
          ScreenBlitter_SetTexture((int)local_20,local_88 + 300);
          ScreenBlitter_BlitUnscaled(local_20,local_7c,local_80,&local_50);
        }
      }
    }
    ScreenBlitter_SetSecondaryTexture((int)local_20,(void *)0x0);
    ScreenBlitter_SetBlendMode((int)local_20,0);
    if (local_1c->nMapFloor == local_74) {
      if (local_5d == '\0') {
        if (local_65 == '\0') {
          pVVar10 = (Vec3 *)(**(code **)(**(int **)local_1c->pad_384 + 0x70))
                                      (*(undefined4 *)local_1c->pad_384);
          GameUIDlg_ProjectMapPosition
                    (local_1c,pVVar10,*(int *)((int)local_1c->pScene + 0x3c),&local_8c,&local_90);
        }
        else {
          pVVar10 = (Vec3 *)(**(code **)(**(int **)local_1c->pad_384 + 0x70))
                                      (*(undefined4 *)local_1c->pad_384);
          GameUIDlg_ProjectMapPosition(local_1c,pVVar10,0x800,&local_8c,&local_90);
        }
      }
      else {
        pVVar10 = (Vec3 *)(**(code **)(**(int **)local_1c->pad_384 + 0x70))
                                    (*(undefined4 *)local_1c->pad_384);
        GameUIDlg_ProjectMapPosition(local_1c,pVVar10,0x7ee,&local_8c,&local_90);
      }
      local_94 = 0;
      if (*(int *)((int)local_1c->pScene + 0x3c) == 0x425) {
        for (local_98 = 0; local_98 < 8; local_98 = local_98 + 1) {
          FixedVec2_Zero(&VStack_40);
          pVVar10 = VisUnit_GetForward(*(int *)local_1c->pad_384);
                    // Map 1061: copy forward X into flat+4 and forward Z into flat+0, producing
                    // flat=(Z,X).
          Fixed_Copy(&VStack_40.nY,&pVVar10->nX);
          pVVar10 = VisUnit_GetForward(*(int *)local_1c->pad_384);
          Fixed_Copy(&VStack_40.nX,&pVVar10->nZ);
          local_a4 = FixedVec2_Dot((Vec2 *)(local_1c->aMapDirectionVectors + local_98 * 2 + 9),
                                   &VStack_40);
          local_ac = FixedVec2_Length(&VStack_40);
          local_b0 = FixedVec2_Length((Vec2 *)(local_1c->aMapDirectionVectors + local_98 * 2 + 9));
          local_a8 = FixedMultiply(&local_ac,&local_b0);
          local_a0 = FixedDivide(&local_a4,&local_a8);
          sVar6 = FixedArcCosine(&local_a0);
          local_9c = (int)sVar6;
                    // Compare angle with 0x1ff and continue only when signed greater; acceptance
                    // <=0x1ff is equivalent to <0x200.
          if (local_9c < 0x200) {
            local_94 = local_98;
            break;
          }
        }
      }
      else {
        for (local_9c = 0; local_9c < 8; local_9c = local_9c + 1) {
          FixedVec2_Zero(&VStack_40);
          pVVar10 = VisUnit_GetForward(*(int *)local_1c->pad_384);
                    // Ordinary maps: copy forward X into flat+0 and forward Z into flat+4,
                    // producing flat=(X,Z).
          Fixed_Copy(&VStack_40.nX,&pVVar10->nX);
          pVVar10 = VisUnit_GetForward(*(int *)local_1c->pad_384);
          Fixed_Copy(&VStack_40.nY,&pVVar10->nZ);
          local_b8 = FixedVec2_Dot((Vec2 *)(local_1c->aMapDirectionVectors + local_9c * 2 + 9),
                                   &VStack_40);
          local_c0 = FixedVec2_Length(&VStack_40);
          local_c4 = FixedVec2_Length((Vec2 *)(local_1c->aMapDirectionVectors + local_9c * 2 + 9));
          local_bc = FixedMultiply(&local_c0,&local_c4);
          local_b4 = FixedDivide(&local_b8,&local_bc);
          sVar6 = FixedArcCosine(&local_b4);
          local_98 = (int)sVar6;
          if (local_98 < 0x200) {
            local_94 = local_9c;
            break;
          }
        }
      }
      if (local_1c->nItemActionOrMapBlinkDirection == 0) {
        local_1c->nCombineSourceOrMapBlinkFrame = local_1c->nCombineSourceOrMapBlinkFrame + -1;
        if (local_1c->nCombineSourceOrMapBlinkFrame < 1) {
          local_1c->nItemActionOrMapBlinkDirection =
               (uint)(local_1c->nItemActionOrMapBlinkDirection == 0);
        }
      }
      else {
        local_1c->nCombineSourceOrMapBlinkFrame = local_1c->nCombineSourceOrMapBlinkFrame + 1;
        if (10 < local_1c->nCombineSourceOrMapBlinkFrame) {
          local_1c->nItemActionOrMapBlinkDirection =
               (uint)(local_1c->nItemActionOrMapBlinkDirection == 0);
        }
      }
      iVar8 = GetTextureWidth((void *)((int)local_1c->pHereTexture + 300));
      local_9c = (int)((ulonglong)((longlong)DAT_0005bfb0 * (longlong)iVar8) >> 0x20) -
                 (iVar8 >> 0x1f);
      iVar8 = local_1c->nCombineSourceOrMapBlinkFrame >> 2;
      local_50 = (iVar8 + ((int)((ulonglong)((longlong)DAT_0005bfb0 * (longlong)iVar8) >> 0x20) -
                          (local_1c->nCombineSourceOrMapBlinkFrame >> 0x1f)) * -3) * local_9c;
      local_48.x = local_50 + local_9c;
      local_4c = local_94 * local_9c;
      local_48.y = local_4c + local_9c;
      local_9c = local_9c >> 1;
      ScreenBlitter_SetTexture((int)local_20,(int)local_1c->pHereTexture + 300);
      ScreenBlitter_SetSecondaryTexture
                ((int)local_20,(void *)((int)local_1c->pHereAlphaTexture + 300));
      ScreenBlitter_BlitUnscaled
                (local_20,(local_8c - local_1c->nMapOffsetX) - local_9c,
                 (local_90 - local_1c->nMapOffsetY) - local_9c,&local_50);
      ScreenBlitter_SetSecondaryTexture((int)local_20,(void *)0x0);
    }
    *(int *)(local_1c->pad_3b4 + 4) = *(int *)(local_1c->pad_3b4 + 4) + 1;
    ScreenBlitter_SetTexture((int)local_20,(int)local_1c->pDoorIdTexture + 300);
    ScreenBlitter_SetBlendMode((int)local_20,4);
    ScreenBlitter_BlitUnscaled(local_20,0,0xd1,(int32_t *)0x0);
    ScreenBlitter_SetBlendMode((int)local_20,0);
    ScreenBlitter_SetTexture((int)local_20,local_58);
    ScreenBlitter_BlitUnscaled(local_20,10,0xe,(int32_t *)0x0);
    ScreenBlitter_SetTexture((int)local_20,(int)local_1c->pHintBarTexture + 300);
    piVar1 = local_20;
    iVar8 = GetTextureHeight((void *)((int)local_1c->pHintBarTexture + 300));
    ScreenBlitter_BlitUnscaled(local_20,0,piVar1[1] - iVar8,(int32_t *)0x0);
    ScreenBlitter_SetTexture((int)local_20,(int)local_1c->pHintLeftTexture + 300);
    piVar1 = local_20;
    iVar8 = GetTextureWidth((void *)((int)local_1c->pHintLeftTexture + 300));
    piVar2 = local_20;
    iVar11 = *piVar1;
    iVar9 = GetTextureHeight((void *)((int)local_1c->pHintLeftTexture + 300));
    ScreenBlitter_BlitUnscaled
              (local_20,(iVar11 - iVar8) + -2,(piVar2[1] - iVar9) + -2,(int32_t *)0x0);
                    // Map pan uses ControlMap_IsActionDown(action, primaryOnly=true,
                    // respectActionGate=false), ten pixels per held direction: left/right then
                    // up/down.
    iVar8 = ControlMap_IsActionDown(local_24,3,true,false);
    if (iVar8 != 0) {
      local_1c->nMapOffsetX = local_1c->nMapOffsetX + -10;
    }
    iVar8 = ControlMap_IsActionDown(local_24,4,true,false);
    if (iVar8 != 0) {
      local_1c->nMapOffsetX = local_1c->nMapOffsetX + 10;
    }
    iVar8 = ControlMap_IsActionDown(local_24,1,true,false);
    if (iVar8 != 0) {
      local_1c->nMapOffsetY = local_1c->nMapOffsetY + -10;
    }
    iVar8 = ControlMap_IsActionDown(local_24,2,true,false);
    if (iVar8 != 0) {
      local_1c->nMapOffsetY = local_1c->nMapOffsetY + 10;
    }
    bVar5 = Input_IsKeyClick(local_28,0x13);
    if ((bVar5) || (bVar5 = Input_IsKeyClick(local_28,8), bVar5)) {
      local_1c->nMapFloor = local_1c->nMapFloor + 1;
      if (local_1c->pMapTexture != (void *)0x0) {
                    // Accept first increments the raw floor, then releases the current map texture
                    // before wrapping. Same-floor recentering may immediately reload it through
                    // ProjectMapPosition; a non-recentering transition leaves it null until the
                    // next render.
        ResManager_ReleaseResource(local_1c->pResourceManager,local_1c->pMapTexture);
        local_1c->pMapTexture = (void *)0x0;
      }
      if (3 < local_1c->nMapFloor) {
        if (*(int *)((int)local_1c->pScene + 0x38) == 5) {
          local_1c->nMapFloor = 0;
        }
        else {
          local_1c->nMapFloor = 1;
        }
      }
      if (local_1c->nMapFloor == local_74) {
        local_9c = *(int *)((int)local_1c->pScene + 0x3c);
        if (local_9c == 0x406) {
          Fixed_Set(&iStack_c8,0xfff60000);
          bVar5 = FixedGreater((int *)(*(int *)local_1c->pad_384 + 0x10),&iStack_c8);
          if (bVar5) {
            local_9c = 0x7ee;
          }
        }
        if (local_9c == 0x41c) {
          Fixed_Set(&iStack_cc,0xfff60000);
          bVar5 = FixedGreater((int *)(*(int *)local_1c->pad_384 + 0x10),&iStack_cc);
          if (bVar5) {
            local_9c = 0x800;
          }
        }
        pVVar10 = (Vec3 *)(**(code **)(**(int **)local_1c->pad_384 + 0x70))
                                    (*(undefined4 *)local_1c->pad_384);
                    // Accept recentering uses effectiveMap and effective currentFloor. For
                    // 1030/1052 only when playerY > -0xa0000, native selects floor 2 and projection
                    // 2030/2048; below the threshold it uses mapId/1000 and the original map ID.
        GameUIDlg_ProjectMapPosition
                  (local_1c,pVVar10,local_9c,&local_1c->nMapOffsetX,&local_1c->nMapOffsetY);
        local_1c->nMapOffsetX = local_1c->nMapOffsetX - (*local_20 >> 1);
        local_1c->nMapOffsetY = local_1c->nMapOffsetY - (local_20[1] >> 1);
      }
    }
  }
  return;
}


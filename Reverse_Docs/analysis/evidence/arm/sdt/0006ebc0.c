// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0006ebc0
// Existing name: GameEngine_Init
// Exact native signature: undefined4 __stdcall GameEngine_Init(Engine * param_1)
// Body: 0x0006ebc0..0x0006f36f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "00071ae4", "name": "AudioManager_SetSoundNameTable"}, {"address": "0006f908", "name": "BindGameStateSubsystems"}, {"address": "000ab4a8", "name": "CloseIoFile"}, {"address": "00098bd4", "name": "CopyWideString"}, {"address": "00055130", "name": "GameUIDlg_Ctor"}, {"address": "000317c8", "name": "GetFilePakFromManager"}, {"address": "00071a5c", "name": "GetTexturePixels"}, {"address": "000a2c90", "name": "HttpSession_Receive_ReturnZero"}, {"address": "00089238", "name": "InitializeAnimationResourceNames"}, {"address": "00070ee0", "name": "InitializeGameState"}, {"address": "00088594", "name": "InitializeSoundResourceNames"}, {"address": "000defdc", "name": "LoadBaseFontResource"}, {"address": "000df514", "name": "LoadSbnFontResource"}, {"address": "000f65e0", "name": "LoadStateSdtResource"}, {"address": "000f4ecc", "name": "LoadStrSdtResource"}, {"address": "00050720", "name": "MainUIDlg_BindEngine"}, {"address": "0004e9c0", "name": "MainUIDlg_Ctor"}, {"address": "0004eca0", "name": "MainUIDlg_Init"}, {"address": "0000f298", "name": "NullLog"}, {"address": "00071b5c", "name": "OpenGameResourceArchive"}, {"address": "000ac628", "name": "OpenIoFile"}, {"address": "000ab864", "name": "ReadIoFile"}, {"address": "00071a84", "name": "Renderer_GetCurrentTexture"}, {"address": "000ab068", "name": "ResolveGamePath"}, {"address": "000a0244", "name": "S3dFilePak_Read"}, {"address": "0009fe60", "name": "S3dFilePak_Select"}, {"address": "0000f21c", "name": "S3dIO_Ctor"}, {"address": "0000f004", "name": "S3dIO_Dtor"}, {"address": "0013472c", "name": "ScriptEngine_Init"}, {"address": "00071b10", "name": "ScriptEngine_ctor"}, {"address": "00071a10", "name": "SetFontRenderProperties"}, {"address": "0001dbbc", "name": "SetUiRenderer"}, {"address": "00049728", "name": "SetUiScreenDescriptor"}, {"address": "000f2c8c", "name": "StartGameEngineTimer"}, {"address": "000de9ec", "name": "StringManager_Ctor"}, {"address": "0013a2d4", "name": "operator_new"}]
// refs: ["0x0000f004", "0x0000f21c", "0x0000f298", "0x00010400", "0x00010678", "0x000106a4", "0x000106d0", "0x000106e4", "0x000106f0", "0x0001dbbc", "0x000317c8", "0x00049728", "0x0004e9c0", "0x0004eca0", "0x00050720", "0x00055130", "0x0006ec94", "0x0006ecb0", "0x0006ed8c", "0x0006eebc", "0x0006ef68", "0x0006ef84", "0x0006f084", "0x0006f16c", "0x0006f1d4", "0x0006f1f0", "0x0006f240", "0x0006f2bc", "0x0006f2f4", "0x0006f370", "0x0006f374", "0x0006f378", "0x0006f37c", "0x0006f380", "0x0006f384", "0x0006f388", "0x0006f38c", "0x0006f390", "0x0006f394", "0x0006f398", "0x0006f908", "0x00070ee0", "0x00071a10", "0x00071a5c", "0x00071a84", "0x00071ae4", "0x00071b10", "0x00071b5c", "0x00088594", "0x00089238", "0x00098bd4", "0x0009fe60", "0x000a0244", "0x000a2c90", "0x000ab068", "0x000ab4a8", "0x000ab864", "0x000ac628", "0x000de9ec", "0x000defdc", "0x000df514", "0x000f2c8c", "0x000f4ecc", "0x000f65e0", "0x0013472c", "0x0013a2d4", "0x0014156c<0x0006f370", "0x00141590<0x0006f374", "0x001415a0<0x0006f378", "0x001415c0<0x0006f37c", "0x001415dc<0x0006f380", "0x00141600<0x0006f384", "0x00141620<0x0006f388", "0x00141644<0x0006f38c", "0x00141664<0x0006f390", "0x00141690<0x0006f394", "0x001416b8<0x0006f398", "0xffffffec"]


// Game startup: open res.spk, initialize script/UI resources, create two StringManagers, load
// basefont.sbn and system.sbn, construct GameMenu, then load state.sdt. See gameengine_api.md and
// sdt_format.md.

undefined4 GameEngine_Init(Engine *param_1)

{
  GameEngine *pGVar1;
  undefined *puVar2;
  StringManager *pSVar3;
  void *pvVar4;
  uint *puVar5;
  undefined4 *puVar6;
  int iVar7;
  uint uVar8;
  wchar16 awStack_230 [256];
  s3dIO sStack_30;
  s3dFilePak *local_20;
  GameEngine *local_1c;
  
  local_1c = (GameEngine *)param_1;
  puVar2 = (undefined *)HttpSession_Receive_ReturnZero();
  param_1[0x19a].log.base.engine = puVar2;
  *(int *)((int)local_1c->pUiManager + 0x40) = local_1c->nLanguage;
  NullLog((wchar16 *)PTR_u_GameEngine_Init__0006f370);
  OpenGameResourceArchive((local_1c->engine).pResourceManager,(wchar16 *)PTR_u_res_spk_0006f374);
  ScriptEngine_ctor((s3dBase *)local_1c->aScriptEngine,(local_1c->engine).base.engine);
  ScriptEngine_Init((int)local_1c->aScriptEngine);
  local_20 = GetFilePakFromManager((local_1c->engine).pResourceManager);
  if (local_1c->nLanguage == 2) {
    LoadStrSdtResource(local_1c->pUiManager,(wchar16 *)PTR_u___uien_str_sdt_0006f378,local_20);
  }
  else {
    LoadStrSdtResource(local_1c->pUiManager,(wchar16 *)PTR_u___ui_str_sdt_0006f37c,local_20);
  }
  SetUiRenderer((int)local_1c->pUiManager,(local_1c->engine).pRenderer);
  SetUiScreenDescriptor((int)local_1c->pUiManager,(local_1c->engine).pScreenBlitter);
  InitializeAnimationResourceNames(local_1c);
  InitializeSoundResourceNames(local_1c);
  AudioManager_SetSoundNameTable
            ((local_1c->engine).pAudioManager,(wchar16 *)(local_1c->aGameState + 0x8200));
  StartGameEngineTimer(&local_1c->engine,0x11);
  pGVar1 = local_1c;
  pSVar3 = operator_new(0x30);
  if (pSVar3 != (StringManager *)0x0) {
    StringManager_Ctor(pSVar3);
  }
  pGVar1->pBaseFont = pSVar3;
  (**(code **)(*(int *)local_1c->pBaseFont + 8))(local_1c->pBaseFont,(local_1c->engine).base.engine)
  ;
  local_20 = GetFilePakFromManager((local_1c->engine).pResourceManager);
  LoadBaseFontResource(local_1c->pBaseFont,local_1c->nLanguage,local_20);
  pvVar4 = (void *)Renderer_GetCurrentTexture((local_1c->engine).pRenderer);
  puVar5 = GetTexturePixels(pvVar4);
  SetFontRenderProperties
            (local_1c->pBaseFont,puVar5,*(int *)(local_1c->engine).pScreenBlitter,
             *(int *)((int)(local_1c->engine).pScreenBlitter + 4));
  pGVar1 = local_1c;
  pSVar3 = operator_new(0x30);
  if (pSVar3 != (StringManager *)0x0) {
    StringManager_Ctor(pSVar3);
  }
  pGVar1->pSecondaryFont = pSVar3;
  (**(code **)(*(int *)local_1c->pSecondaryFont + 8))
            (local_1c->pSecondaryFont,(local_1c->engine).base.engine);
  LoadBaseFontResource(local_1c->pSecondaryFont,local_1c->nLanguage,local_20);
  if (local_1c->nLanguage == 2) {
    LoadSbnFontResource(local_1c->pSecondaryFont,(wchar16 *)PTR_u___uien_system_sbn_0006f380,
                        local_20);
  }
  else {
    LoadSbnFontResource(local_1c->pSecondaryFont,(wchar16 *)PTR_u___ui_system_sbn_0006f384,local_20)
    ;
  }
  pvVar4 = (void *)Renderer_GetCurrentTexture((local_1c->engine).pRenderer);
  puVar5 = GetTexturePixels(pvVar4);
  SetFontRenderProperties
            (local_1c->pSecondaryFont,puVar5,*(int *)(local_1c->engine).pScreenBlitter,
             *(int *)((int)(local_1c->engine).pScreenBlitter + 4));
  pGVar1 = local_1c;
  *(void **)((int)local_1c->pUiManager + 0x24) = local_1c->pSecondaryFont;
  puVar6 = operator_new(0x2ac);
  if (puVar6 != (undefined4 *)0x0) {
    MainUIDlg_Ctor(puVar6,(int)local_1c->pUiManager,0,0,(local_1c->engine).nWidth,
                   (local_1c->engine).nHeight);
  }
  pGVar1->pGameMenu = puVar6;
  MainUIDlg_BindEngine((int)local_1c->pGameMenu,(int)local_1c);
  *(void **)((int)local_1c->pGameMenu + 0x2a4) = (local_1c->engine).pResourceManager;
  MainUIDlg_Init((int)local_1c->pGameMenu);
  pvVar4 = local_1c->pScene;
  puVar6 = operator_new(0x524);
  if (puVar6 != (undefined4 *)0x0) {
    GameUIDlg_Ctor(puVar6,(int)local_1c->pUiManager,0,0,(local_1c->engine).nWidth,
                   (local_1c->engine).nHeight);
  }
  *(undefined4 **)((int)pvVar4 + 0x90c) = puVar6;
  *(GameEngine **)(*(int *)((int)local_1c->pScene + 0x90c) + 0x38c) = local_1c;
  local_20 = GetFilePakFromManager((local_1c->engine).pResourceManager);
  if (local_1c->nLanguage == 2) {
    LoadStateSdtResource(local_1c->pUiManager,(wchar16 *)PTR_u___uien_state_sdt_0006f388,local_20);
  }
  else {
    LoadStateSdtResource(local_1c->pUiManager,(wchar16 *)PTR_u___ui_state_sdt_0006f38c,local_20);
  }
  iVar7 = S3dFilePak_Select(local_20,(wchar16 *)PTR_u___common_message_sdt_0006f390);
  if (iVar7 == 0) {
    S3dFilePak_Read(local_20,local_1c->aRemainingState + 0x958,0x100);
    S3dFilePak_Read(local_20,local_1c->aRemainingState + 0xa58,0x100);
  }
  else {
    S3dIO_Ctor(&sStack_30);
    CopyWideString(awStack_230,(wchar16 *)PTR_u_common_message_sdt_0006f394);
    ResolveGamePath(awStack_230);
    uVar8 = OpenIoFile(&sStack_30,awStack_230,(wchar16 *)PTR_DAT_0006f398);
    if (uVar8 == 0) {
      S3dIO_Dtor(&sStack_30);
      return 3;
    }
    ReadIoFile(&sStack_30,local_1c->aRemainingState + 0x958,0x100);
    ReadIoFile(&sStack_30,local_1c->aRemainingState + 0xa58,0x100);
    CloseIoFile(&sStack_30);
    S3dIO_Dtor(&sStack_30);
  }
  BindGameStateSubsystems((int)local_1c);
  InitializeGameState(local_1c,0,0);
  *(undefined4 *)(local_1c->aScriptEngine + 0x3c38) = 0;
  *(undefined4 *)(local_1c->aScriptEngine + 0x3c64) = 0;
  *(undefined4 *)(local_1c->aScriptEngine + 0x3c90) = 0;
  *(undefined4 *)(local_1c->aScriptEngine + 0x3ca4) = 0;
  return 0;
}


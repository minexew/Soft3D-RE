// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e4e78
// Existing name: ResManager_GetResource
// Exact native signature: void * __stdcall ResManager_GetResource(void * this, uint resourceType, int cacheLevel, wchar16 * name, wchar16 * directory)
// Body: 0x000e4e78..0x000e536b
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: [{"address": "000e4ed8", "name": "switchD", "relative_offset": 96, "source": "ANALYSIS"}, {"address": "000e4ef0", "name": "caseD_0", "relative_offset": 120, "source": "ANALYSIS"}, {"address": "000e4f04", "name": "caseD_1", "relative_offset": 140, "source": "ANALYSIS"}, {"address": "000e4f18", "name": "caseD_2", "relative_offset": 160, "source": "ANALYSIS"}, {"address": "000e4f2c", "name": "caseD_3", "relative_offset": 180, "source": "ANALYSIS"}, {"address": "000e4f3c", "name": "default", "relative_offset": 196, "source": "ANALYSIS"}, {"address": "000e50e4", "name": "switchD", "relative_offset": 620, "source": "ANALYSIS"}, {"address": "000e50e8", "name": "default", "relative_offset": 624, "source": "ANALYSIS"}, {"address": "000e50fc", "name": "caseD_0", "relative_offset": 644, "source": "ANALYSIS"}, {"address": "000e5154", "name": "caseD_1", "relative_offset": 732, "source": "ANALYSIS"}, {"address": "000e51ac", "name": "caseD_2", "relative_offset": 820, "source": "ANALYSIS"}, {"address": "000e5204", "name": "caseD_3", "relative_offset": 908, "source": "ANALYSIS"}]
// callers: [{"address": "0004bbc8", "name": "AboutDlg_Update"}, {"address": "001142a4", "name": "AudioManager_LoadSoundInstanceByIndex"}, {"address": "00113820", "name": "AudioManager_PlayMusic"}, {"address": "00113950", "name": "AudioManager_PlaySoundByName"}, {"address": "00082918", "name": "Breakable_LoadState"}, {"address": "00082854", "name": "Breakable_SetBreakSound"}, {"address": "0010f838", "name": "Bsp_LoadModels"}, {"address": "0010e948", "name": "Bsp_LoadTexInfo"}, {"address": "0008bca0", "name": "BullyDay3_InitializeAnimations"}, {"address": "0008bff4", "name": "BullyDay3_InitializeSounds"}, {"address": "0008d230", "name": "BullyDay3_ReceivePlayerAttack"}, {"address": "0008c37c", "name": "BullyDay3_Spawn"}, {"address": "000237a8", "name": "BullyDay5_InitializeAnimations"}, {"address": "000239bc", "name": "BullyDay5_InitializeSounds"}, {"address": "00081d0c", "name": "Bully_InitializeAnimations"}, {"address": "00081e50", "name": "Bully_InitializeSounds"}, {"address": "0001f834", "name": "DarkKen_InitializeAnimations"}, {"address": "0001fb58", "name": "DarkKen_InitializeSounds"}, {"address": "000fbec8", "name": "DialogManager_GetTextureResource"}, {"address": "000f6838", "name": "DialogManager_InternTextureName"}, {"address": "000229bc", "name": "ElectricSaw_InitializeAnimations"}, {"address": "000541f4", "name": "EnemyBloodSplat_LoadResources"}, {"address": "0007376c", "name": "Enemy_SetAnimationResource"}, {"address": "00073818", "name": "Enemy_SetSoundResource"}, {"address": "00092164", "name": "FatMaid_InitializeAnimations"}, {"address": "0009230c", "name": "FatMaid_InitializeSounds"}, {"address": "00066c48", "name": "GameSI_CreatePositionalSound"}, {"address": "0006a4f4", "name": "GameSI_SetEnemyAnimation"}, {"address": "00067ab8", "name": "GameSI_SetPlayerAnimation"}, {"address": "00055360", "name": "GameUIDlg_Initialize"}, {"address": "0006149c", "name": "GameUIDlg_LoadMapTexture"}, {"address": "0005cf24", "name": "GameUIDlg_RenderFiles"}, {"address": "0005ddbc", "name": "GameUIDlg_RenderHideMask"}, {"address": "0005af24", "name": "GameUIDlg_RenderMap"}, {"address": "000562dc", "name": "GameUI_LoadDayResources"}, {"address": "0008f93c", "name": "Ghost_InitializeSounds"}, {"address": "00037d80", "name": "GunFire_LoadTextures"}, {"address": "0001e640", "name": "Kate_InitializeAnimations"}, {"address": "0001e6fc", "name": "Kate_InitializeSounds"}, {"address": "000903d8", "name": "Lamper_InitializeAnimations"}, {"address": "0009051c", "name": "Lamper_InitializeSounds"}, {"address": "000ee6e8", "name": "Lensflare_LoadElement"}, {"address": "0004b2b8", "name": "LoadDlg_DrawSaveNumber"}, {"address": "00015b7c", "name": "Lord_InitializeAnimations"}, {"address": "00016548", "name": "Lord_InitializeSounds"}, {"address": "00051c48", "name": "Maid2_InitializeAnimations"}, {"address": "00051d98", "name": "Maid2_InitializeSounds"}, {"address": "00052308", "name": "Maid3_InitializeAnimations"}, {"address": "00052458", "name": "Maid3_InitializeSounds"}, {"address": "000515ac", "name": "Maid_InitializeAnimations"}]
// callees: [{"address": "00114f6c", "name": "Animation_Ctor"}, {"address": "00114960", "name": "AudioData_Ctor"}, {"address": "00098bd4", "name": "CopyWideString"}, {"address": "000e7c14", "name": "ObjectRes_Ctor"}, {"address": "000e5584", "name": "ResourceCache_Find"}, {"address": "000e570c", "name": "ResourceCache_Insert"}, {"address": "000e5640", "name": "ResourceCache_Remove"}, {"address": "000e4db8", "name": "Resource_Initialize"}, {"address": "0000f1b4", "name": "S3dLog_Ctor"}, {"address": "0000f05c", "name": "S3dLog_Dtor"}, {"address": "0000eea4", "name": "TextureRes_Ctor"}, {"address": "000acca8", "name": "WideSprintf"}, {"address": "00098ce0", "name": "WideStrcat"}, {"address": "00098b7c", "name": "WideStringLength"}, {"address": "0013a2d4", "name": "operator_new"}]
// refs: ["0x0000005c<0x0015c848", "0x0000eea4", "0x0000f05c", "0x0000f1b4", "0x00098b7c", "0x00098bd4", "0x00098ce0", "0x000acca8", "0x000e4db8", "0x000e4ebc", "0x000e4ed0", "0x000e4ee0", "0x000e4ef0<0x000e4ee0", "0x000e4f3c", "0x000e4f58", "0x000e4f78", "0x000e4fa4", "0x000e4fbc", "0x000e4ff4", "0x000e5020", "0x000e50b8", "0x000e50cc", "0x000e50dc", "0x000e50ec", "0x000e50fc<0x000e50ec", "0x000e5148", "0x000e51a0", "0x000e51f8", "0x000e5250", "0x000e5270", "0x000e52f0", "0x000e52f8", "0x000e530c", "0x000e5360", "0x000e536c", "0x000e5370", "0x000e5374", "0x000e5378", "0x000e537c", "0x000e5380", "0x000e5384", "0x000e5388", "0x000e538c", "0x000e5584", "0x000e5640", "0x000e570c", "0x000e7c14", "0x00114960", "0x00114f6c", "0x0013a2d4", "0x001547e8", "0x001547f8", "0x00154808", "0x00154818", "0x00154828", "0x0015483c", "0x00154840", "0x00154848", "0x0015484c", "0x0015c7e8<0x000e536c", "0x0015c7f8<0x000e5370", "0x0015c808<0x000e5374", "0x0015c818<0x000e5378", "0x0015c828<0x000e537c", "0x0015c83c<0x000e5380", "0x0015c840<0x000e5384", "0x0015c848<0x000e5388", "0x0015c84c<0x000e538c"]


// Verified resource manager lookup and construction.
// Types 0..3 map sau/soj/sai/stx. Normalizes directory, searches cache levels 0..3, promotes only
// to a lower requested level, otherwise constructs/loads/inserts. Cached type is not checked; load
// failure deletes and returns null.

void * ResManager_GetResource
                 (void *this,uint resourceType,int cacheLevel,wchar16 *name,wchar16 *directory)

{
  int iVar1;
  int *piVar2;
  int *local_210;
  int local_208;
  int *local_204;
  wchar16 awStack_200 [64];
  wchar16 awStack_180 [32];
  wchar16 awStack_140 [128];
  s3dLog sStack_40;
  wchar16 *local_28;
  int local_24;
  uint local_20;
  void *local_1c;
  
  local_28 = name;
  local_24 = cacheLevel;
  local_20 = resourceType;
  local_1c = this;
  S3dLog_Ctor(&sStack_40);
  if ((local_28 == (wchar16 *)0x0) || (iVar1 = WideStringLength(local_28), iVar1 == 0)) {
    S3dLog_Dtor(&sStack_40);
    local_210 = (int *)0x0;
  }
  else {
    switch(local_20) {
    case 0:
      WideSprintf(awStack_180,(wchar16 *)PTR_u__s_sau_000e536c,local_28);
      break;
    case 1:
      WideSprintf(awStack_180,(wchar16 *)PTR_u__s_soj_000e5370,local_28);
      break;
    case 2:
      WideSprintf(awStack_180,(wchar16 *)PTR_u__s_sai_000e5374,local_28);
      break;
    case 3:
      WideSprintf(awStack_180,(wchar16 *)PTR_u__s_stx_000e5378,local_28);
    }
    if (directory == (wchar16 *)0x0) {
      CopyWideString(awStack_200,(wchar16 *)PTR_u___common__000e537c);
    }
    else {
      if (*directory == L'.') {
        CopyWideString(awStack_200,directory);
      }
      else if (*directory == L'\\') {
        CopyWideString(awStack_200,(wchar16 *)PTR_DAT_000e5380);
        WideStrcat(awStack_200,directory);
      }
      else {
        CopyWideString(awStack_200,(wchar16 *)PTR_DAT_000e5384);
        WideStrcat(awStack_200,directory);
      }
      iVar1 = WideStringLength(directory);
      if (directory[iVar1 + -1] != L'\\') {
        WideStrcat(awStack_200,(short *)PTR_DAT_000e5388);
      }
    }
    WideSprintf(awStack_140,(wchar16 *)PTR_u__s_s_000e538c,awStack_200,awStack_180);
    local_204 = (int *)0x0;
    for (local_208 = 0; local_208 < 4; local_208 = local_208 + 1) {
      ResourceCache_Find((ResourceCache *)((int)local_1c + local_208 * 8 + 8),&local_204,awStack_140
                        );
      if (local_204 != (int *)0x0) {
        if (local_24 < local_208) {
          ResourceCache_Remove((ResourceCache *)((int)local_1c + local_208 * 8 + 8),awStack_140);
          ResourceCache_Insert
                    ((ResourceCache *)((int)local_1c + local_24 * 8 + 8),awStack_140,&local_204);
        }
        piVar2 = local_204;
        S3dLog_Dtor(&sStack_40);
        return piVar2;
      }
    }
    switch(local_20) {
    case 0:
      piVar2 = operator_new(0x134);
      if (piVar2 != (int *)0x0) {
        AudioData_Ctor(piVar2);
      }
      local_204 = piVar2;
      break;
    case 1:
      piVar2 = operator_new(0x15c);
      if (piVar2 != (int *)0x0) {
        ObjectRes_Ctor(piVar2);
      }
      local_204 = piVar2;
      break;
    case 2:
      piVar2 = operator_new(0x178);
      if (piVar2 != (int *)0x0) {
        Animation_Ctor(piVar2);
      }
      local_204 = piVar2;
      break;
    case 3:
      piVar2 = operator_new(0x184);
      if (piVar2 != (int *)0x0) {
        TextureRes_Ctor(piVar2);
      }
      local_204 = piVar2;
      break;
    default:
      S3dLog_Dtor(&sStack_40);
      return (void *)0x0;
    }
    (**(code **)(*local_204 + 8))(local_204,*(undefined4 *)((int)local_1c + 4));
    iVar1 = Resource_Initialize(local_204,awStack_180,awStack_200,
                                (s3dFilePak *)((int)local_1c + 0x28));
    if (iVar1 == 0) {
      ResourceCache_Insert
                ((ResourceCache *)((int)local_1c + local_24 * 8 + 8),awStack_140,&local_204);
      local_210 = local_204;
      S3dLog_Dtor(&sStack_40);
    }
    else {
      if (local_204 != (int *)0x0) {
        if (local_204 != (int *)0x0) {
          (**(code **)(*local_204 + 4))(local_204);
        }
        local_204 = (int *)0x0;
      }
      S3dLog_Dtor(&sStack_40);
      local_210 = (int *)0x0;
    }
  }
  return local_210;
}


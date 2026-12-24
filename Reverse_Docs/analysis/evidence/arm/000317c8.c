// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000317c8
// Existing name: GetFilePakFromManager
// Exact native signature: s3dFilePak * __stdcall GetFilePakFromManager(void * manager)
// Body: 0x000317c8..0x000317ef
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00078620", "name": "CameraTrigger_LoadEntity"}, {"address": "0009639c", "name": "DebugConsole_LoadMapSpawn"}, {"address": "0006ebc0", "name": "GameEngine_Init"}, {"address": "0007183c", "name": "GameEngine_LoadScriptArchive"}, {"address": "000660b4", "name": "GameSI_SetCameraMode"}, {"address": "00046750", "name": "LoadEnemyInfoSdt"}, {"address": "00046288", "name": "LoadGameItemSdt"}, {"address": "00045d98", "name": "LoadItemDataSdt"}, {"address": "0010c174", "name": "LoadSbpMapChunks"}, {"address": "0002bffc", "name": "Scene_InitRendering"}, {"address": "0002c3e0", "name": "Scene_LoadDay"}, {"address": "0002f864", "name": "Scene_LoadSave"}, {"address": "0002d100", "name": "Scene_Update"}]
// callees: []
// refs: []


s3dFilePak * GetFilePakFromManager(void *manager)

{
  return (s3dFilePak *)((int)manager + 0x28);
}


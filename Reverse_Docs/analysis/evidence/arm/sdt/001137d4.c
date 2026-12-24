// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x001137d4
// Existing name: AudioManager_PlaySoundByIndex
// Exact native signature: void __stdcall AudioManager_PlaySoundByIndex(void * manager, int nameIndex, uchar looping)
// Body: 0x001137d4..0x0011381f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0004d2d4", "name": "AboutDlg_HandleInput"}, {"address": "0004bbc8", "name": "AboutDlg_Update"}, {"address": "0005e570", "name": "GameUIDlg_RenderDialog"}, {"address": "00059ee0", "name": "GameUIDlg_RenderSaveMenu"}, {"address": "000566cc", "name": "GameUIDlg_Update"}, {"address": "0005d8e0", "name": "GameUIDlg_UpdateControlBindings"}, {"address": "000610e0", "name": "GameUI_OpenMap"}, {"address": "0004dfd0", "name": "HelpDlg_HandleInput"}, {"address": "0004af0c", "name": "LoadDlg_Update"}, {"address": "0004f0cc", "name": "MainUIDlg_Update"}, {"address": "00049ec0", "name": "OptionDlg_Update"}, {"address": "0004a760", "name": "OptionDlg_UpdateControlBindings"}, {"address": "0002d100", "name": "Scene_Update"}, {"address": "000da218", "name": "VisUnit_PlaySoundByIndex"}]
// callees: [{"address": "00113950", "name": "AudioManager_PlaySoundByName"}]
// refs: ["0x00113950"]


// Plays the wide name at tableBase + nameIndex * 0x80. The table base includes reserved empty slot
// 0; the first initialized sound name is at index 1.

void AudioManager_PlaySoundByIndex(void *manager,int nameIndex,uchar looping)

{
  AudioManager_PlaySoundByName(manager,(wchar16 *)(nameIndex * 0x80 + *(int *)manager),looping);
  return;
}


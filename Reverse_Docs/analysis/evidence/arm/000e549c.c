// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e549c
// Existing name: ResManager_ReleaseResource
// Exact native signature: void __stdcall ResManager_ReleaseResource(void * this, void * resource)
// Body: 0x000e549c..0x000e555b
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0005af24", "name": "GameUIDlg_RenderMap"}, {"address": "000566cc", "name": "GameUIDlg_Update"}, {"address": "000507f4", "name": "MainUIDlg_DrawAuthorization"}]
// callees: [{"address": "000e5640", "name": "ResourceCache_Remove"}, {"address": "000e555c", "name": "Resource_GetPath"}]
// refs: ["0x000e54c4", "0x000e54cc", "0x000e5508", "0x000e5518", "0x000e554c", "0x000e5554", "0x000e555c", "0x000e5640"]


void ResManager_ReleaseResource(void *this,void *resource)

{
  wchar16 *key;
  int iVar1;
  int local_1c;
  
  if (resource != (void *)0x0) {
    for (local_1c = 0; local_1c < 4; local_1c = local_1c + 1) {
      key = Resource_GetPath(resource);
      iVar1 = ResourceCache_Remove((ResourceCache *)((int)this + local_1c * 8 + 8),key);
      if (iVar1 != 0) break;
    }
    if ((resource != (void *)0x0) && (resource != (void *)0x0)) {
      (**(code **)(*(int *)resource + 4))(resource);
    }
  }
  return;
}


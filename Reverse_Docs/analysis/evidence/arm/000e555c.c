// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e555c
// Existing name: Resource_GetPath
// Exact native signature: wchar16 * __stdcall Resource_GetPath(void * this)
// Body: 0x000e555c..0x000e5583
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000e549c", "name": "ResManager_ReleaseResource"}]
// callees: []
// refs: []


wchar16 * Resource_GetPath(void *this)

{
  return (wchar16 *)((int)this + 0x28);
}


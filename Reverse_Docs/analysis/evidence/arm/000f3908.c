// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000f3908
// Existing name: ResourceCache_Dtor
// Exact native signature: void * __stdcall ResourceCache_Dtor(void * this)
// Body: 0x000f3908..0x000f396b
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000f3a74", "name": "ResManager_DeletingDtor"}, {"address": "000f3bf4", "name": "ResManager_Dtor"}]
// callees: [{"address": "000e5b18", "name": "ResourceCache_ClearNodes"}, {"address": "0013a08c", "name": "operator_delete_array"}]
// refs: ["0x000e5b18", "0x000f3950", "0x000f395c", "0x0013a08c"]


void * ResourceCache_Dtor(void *this)

{
  ResourceCache_ClearNodes(this);
  if (*(int *)((int)this + 4) != 0) {
    if (*(int *)((int)this + 4) != 0) {
      operator_delete_array(*(void **)((int)this + 4));
    }
    *(undefined4 *)((int)this + 4) = 0;
  }
  return this;
}


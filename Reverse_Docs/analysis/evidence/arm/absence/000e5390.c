// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e5390
// Existing name: ResManager_ClearCache
// Exact native signature: void __stdcall ResManager_ClearCache(void * this, int cacheLevel)
// Body: 0x000e5390..0x000e549b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00070ee0", "name": "InitializeGameState"}, {"address": "000f3a74", "name": "ResManager_DeletingDtor"}, {"address": "000f3bf4", "name": "ResManager_Dtor"}, {"address": "0002c6bc", "name": "Scene_ClearDayResources"}, {"address": "0002c700", "name": "Scene_UnloadLevel"}]
// callees: [{"address": "000e5980", "name": "CollectCacheResourcePointers"}, {"address": "000e5a4c", "name": "PointerVector_AtDuplicate3"}, {"address": "000e5868", "name": "PointerVector_CtorDuplicate3"}, {"address": "000e5924", "name": "PointerVector_DtorDuplicate3"}, {"address": "000e5a24", "name": "PointerVector_SizeDuplicate2"}, {"address": "000e5b18", "name": "ResourceCache_ClearNodes"}]
// refs: ["0x000e53e0", "0x000e543c", "0x000e5444", "0x000e5454", "0x000e5868", "0x000e5924", "0x000e5980", "0x000e5a24", "0x000e5a4c", "0x000e5b18"]


// P12 native lifetime: ClearCache gathers resource pointers, deletes each resource through its
// deleting destructor, then frees cache nodes. Native pooled-unit pointers can therefore dangle.
// Portable intentionally retires evicted/released objects until manager destruction as a
// host-memory-safety difference; this comment does not change or describe native retention.

void ResManager_ClearCache(void *this,int cacheLevel)

{
  int iVar1;
  int *piVar2;
  int local_34;
  PointerVector PStack_30;
  int local_20;
  void *local_1c;
  
  local_20 = cacheLevel;
  local_1c = this;
  PointerVector_CtorDuplicate3(&PStack_30.dwCount,0,0x40);
  CollectCacheResourcePointers((ResourceCache *)((int)local_1c + local_20 * 8 + 8),&PStack_30);
  for (local_34 = 0; iVar1 = PointerVector_SizeDuplicate2(&PStack_30.dwCount), local_34 < iVar1;
      local_34 = local_34 + 1) {
    piVar2 = (int *)PointerVector_AtDuplicate3((int *)&PStack_30,local_34);
    piVar2 = (int *)*piVar2;
    if ((piVar2 != (int *)0x0) && (piVar2 != (int *)0x0)) {
      (**(code **)(*piVar2 + 4))(piVar2);
    }
  }
  ResourceCache_ClearNodes((ResourceCache *)((int)local_1c + local_20 * 8 + 8));
  PointerVector_DtorDuplicate3((int)&PStack_30);
  return;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e5980
// Existing name: CollectCacheResourcePointers
// Exact native signature: void __stdcall CollectCacheResourcePointers(ResourceCache * this, PointerVector * output)
// Body: 0x000e5980..0x000e5a23
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000e5390", "name": "ResManager_ClearCache"}]
// callees: [{"address": "000e5cac", "name": "PointerVector_PushBackDuplicate2"}]
// refs: ["0x000e59a0", "0x000e59dc", "0x000e5a0c", "0x000e5a1c", "0x000e5cac"]


// Verified resource-cache pointer collector.
// Walks all buckets/chains and pushes each node resource pointer (+0x100) into PointerVector. This
// is not BSP dynamic-light collection; the former Bsp_CollectDynamicLights name was wrong.

void CollectCacheResourcePointers(ResourceCache *this,PointerVector *output)

{
  int local_20;
  ResourceCacheNode *local_1c;
  
  for (local_20 = 0; local_20 < (int)this->dwBucketCount; local_20 = local_20 + 1) {
    for (local_1c = this->pBuckets[local_20].pNext; local_1c != (ResourceCacheNode *)0x0;
        local_1c = local_1c->pNext) {
      PointerVector_PushBackDuplicate2((int *)output,&local_1c->pResource);
    }
  }
  return;
}


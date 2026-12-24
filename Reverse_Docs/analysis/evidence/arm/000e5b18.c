// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e5b18
// Existing name: ResourceCache_ClearNodes
// Exact native signature: void __stdcall ResourceCache_ClearNodes(ResourceCache * this)
// Body: 0x000e5b18..0x000e5bcf
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000e5390", "name": "ResManager_ClearCache"}, {"address": "000f3908", "name": "ResourceCache_Dtor"}]
// callees: [{"address": "000e5c5c", "name": "ResourceCache_DeleteNode"}]
// refs: ["0x000e5b34", "0x000e5b70", "0x000e5b90", "0x000e5bc8", "0x000e5c5c"]


void ResourceCache_ClearNodes(ResourceCache *this)

{
  int local_1c;
  ResourceCacheNode *local_18;
  
  for (local_1c = 0; local_1c < (int)this->dwBucketCount; local_1c = local_1c + 1) {
    for (local_18 = this->pBuckets[local_1c].pNext; local_18 != (ResourceCacheNode *)0x0;
        local_18 = ResourceCache_DeleteNode(this,local_18)) {
    }
    this->pBuckets[local_1c].pNext = (ResourceCacheNode *)0x0;
  }
  return;
}


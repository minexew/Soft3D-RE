// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e5584
// Existing name: ResourceCache_Find
// Exact native signature: int __stdcall ResourceCache_Find(ResourceCache * this, void * * resource, wchar16 * key)
// Body: 0x000e5584..0x000e563f
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000e4e78", "name": "ResManager_GetResource"}]
// callees: [{"address": "000e5bd0", "name": "ResourceCache_Hash"}, {"address": "00098e2c", "name": "wcscmp"}]
// refs: ["0x00098e2c", "0x000e55e0", "0x000e561c", "0x000e562c", "0x000e5bd0"]


int ResourceCache_Find(ResourceCache *this,void **resource,wchar16 *key)

{
  uint uVar1;
  int iVar2;
  ResourceCacheNode *local_24;
  
  uVar1 = ResourceCache_Hash(this,key);
  local_24 = this->pBuckets[uVar1].pNext;
  while( true ) {
    if (local_24 == (ResourceCacheNode *)0x0) {
      return 0;
    }
    iVar2 = wcscmp((ushort *)local_24,(ushort *)key);
    if (iVar2 == 0) break;
    local_24 = local_24->pNext;
  }
  *resource = local_24->pResource;
  return 1;
}


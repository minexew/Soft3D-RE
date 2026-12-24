// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e5640
// Existing name: ResourceCache_Remove
// Exact native signature: int __stdcall ResourceCache_Remove(ResourceCache * this, wchar16 * key)
// Body: 0x000e5640..0x000e570b
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000e4e78", "name": "ResManager_GetResource"}, {"address": "000e549c", "name": "ResManager_ReleaseResource"}]
// callees: [{"address": "000e5c5c", "name": "ResourceCache_DeleteNode"}, {"address": "000e5bd0", "name": "ResourceCache_Hash"}, {"address": "00098e2c", "name": "wcscmp"}]
// refs: ["0x00098e2c", "0x000e56a0", "0x000e56e0", "0x000e56f8", "0x000e5bd0", "0x000e5c5c"]


int ResourceCache_Remove(ResourceCache *this,wchar16 *key)

{
  uint uVar1;
  int iVar2;
  ResourceCacheNode *pRVar3;
  ResourceCacheNode *local_2c;
  ResourceCacheNode *local_28;
  
  uVar1 = ResourceCache_Hash(this,key);
  local_2c = this->pBuckets + uVar1;
  local_28 = local_2c->pNext;
  while( true ) {
    if (local_28 == (ResourceCacheNode *)0x0) {
      return 0;
    }
    iVar2 = wcscmp((ushort *)local_28,(ushort *)key);
    if (iVar2 == 0) break;
    local_2c = local_28;
    local_28 = local_28->pNext;
  }
  pRVar3 = ResourceCache_DeleteNode(this,local_28);
  local_2c->pNext = pRVar3;
  return 1;
}


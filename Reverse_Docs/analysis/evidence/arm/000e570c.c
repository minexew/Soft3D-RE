// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e570c
// Existing name: ResourceCache_Insert
// Exact native signature: int __stdcall ResourceCache_Insert(ResourceCache * this, wchar16 * key, void * * resource)
// Body: 0x000e570c..0x000e5867
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000e4e78", "name": "ResManager_GetResource"}]
// callees: [{"address": "00098bd4", "name": "CopyWideString"}, {"address": "000e5bd0", "name": "ResourceCache_Hash"}, {"address": "0013a09c", "name": "memset"}, {"address": "0013a18c", "name": "operator_delete"}, {"address": "0013a2d4", "name": "operator_new"}, {"address": "00098e2c", "name": "wcscmp"}]
// refs: ["0x00098bd4", "0x00098e2c", "0x000e5764", "0x000e57b8", "0x000e57f8", "0x000e5804", "0x000e5814", "0x000e585c", "0x000e5bd0", "0x0013a09c", "0x0013a18c", "0x0013a2d4"]


// Verified native cache duplicate-key defect.
// Insertion compares bucket-record garbage and never compares the last actual node, so duplicate
// keys can link successfully. Portable rejects duplicates deterministically as an ownership-safety
// difference; normal GetResource lookup-before-insert does not reach this edge.

int ResourceCache_Insert(ResourceCache *this,wchar16 *key,void **resource)

{
  ResourceCacheNode *destination;
  uint uVar1;
  int iVar2;
  int local_2c;
  ResourceCacheNode *local_28;
  
  destination = operator_new(0x108);
  if (destination == (ResourceCacheNode *)0x0) {
    local_2c = 0;
  }
  else {
    memset(destination,0,0x108);
    uVar1 = ResourceCache_Hash(this,key);
                    // When current->next is null, insertion proceeds without comparing
                    // current->key; the last actual node is skipped.
    for (local_28 = this->pBuckets + uVar1; local_28->pNext != (ResourceCacheNode *)0x0;
        local_28 = local_28->pNext) {
      iVar2 = wcscmp((ushort *)key,(ushort *)local_28);
      if (iVar2 == 0) {
        if (destination != (ResourceCacheNode *)0x0) {
          operator_delete(destination);
        }
        return 0;
      }
    }
    local_28->pNext = destination;
    destination->pNext = (ResourceCacheNode *)0x0;
    destination->pResource = *resource;
    destination->dwHash = uVar1;
    CopyWideString((wchar16 *)destination,key);
    local_2c = 1;
  }
  return local_2c;
}


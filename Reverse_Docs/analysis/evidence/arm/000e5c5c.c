// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e5c5c
// Existing name: ResourceCache_DeleteNode
// Exact native signature: ResourceCacheNode * __stdcall ResourceCache_DeleteNode(ResourceCache * this, ResourceCacheNode * node)
// Body: 0x000e5c5c..0x000e5cab
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000e5b18", "name": "ResourceCache_ClearNodes"}, {"address": "000e5640", "name": "ResourceCache_Remove"}]
// callees: [{"address": "0013a18c", "name": "operator_delete"}]
// refs: ["0x000e5c9c", "0x0013a18c"]


ResourceCacheNode * ResourceCache_DeleteNode(ResourceCache *this,ResourceCacheNode *node)

{
  ResourceCacheNode *pRVar1;
  
  pRVar1 = node->pNext;
  if (node != (ResourceCacheNode *)0x0) {
    operator_delete(node);
  }
  return pRVar1;
}


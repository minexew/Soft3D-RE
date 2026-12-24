// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000f385c
// Existing name: ResourceCache_Ctor
// Exact native signature: ResourceCache * __stdcall ResourceCache_Ctor(ResourceCache * this, int bucketCount)
// Body: 0x000f385c..0x000f3907
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000f3450", "name": "ResManager_Ctor"}]
// callees: [{"address": "00139f4c", "name": "operator_new_array"}]
// refs: ["0x000f38ac", "0x000f38f8", "0x00139f4c"]


ResourceCache * ResourceCache_Ctor(ResourceCache *this,int bucketCount)

{
  ResourceCacheNode *pRVar1;
  int local_24;
  
  this->dwBucketCount = bucketCount;
  pRVar1 = operator_new_array(this->dwBucketCount * 0x108);
  this->pBuckets = pRVar1;
  for (local_24 = 0; local_24 < (int)this->dwBucketCount; local_24 = local_24 + 1) {
    this->pBuckets[local_24].pNext = (ResourceCacheNode *)0x0;
  }
  return this;
}


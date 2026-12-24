// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e5bd0
// Existing name: ResourceCache_Hash
// Exact native signature: uint __stdcall ResourceCache_Hash(ResourceCache * this, wchar16 * key)
// Body: 0x000e5bd0..0x000e5c5b
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000e5584", "name": "ResourceCache_Find"}, {"address": "000e570c", "name": "ResourceCache_Insert"}, {"address": "000e5640", "name": "ResourceCache_Remove"}]
// callees: [{"address": "0013a19c", "name": "__aeabi_uidivmod"}]
// refs: ["0x000e5bf0", "0x000e5c3c", "0x0013a19c"]


uint ResourceCache_Hash(ResourceCache *this,wchar16 *key)

{
  uint extraout_r1;
  int local_1c;
  wchar16 *local_18;
  
  local_1c = 0;
  for (local_18 = key; *local_18 != L'\0'; local_18 = local_18 + 1) {
    local_1c = local_1c * 0x21 + (uint)(ushort)*local_18;
  }
  __aeabi_uidivmod(local_1c,this->dwBucketCount);
  return extraout_r1;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000f3450
// Existing name: ResManager_Ctor
// Exact native signature: void * __stdcall ResManager_Ctor(void * this)
// Body: 0x000f3450..0x000f35c3
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000f1584", "name": "S3dEngine_ctor"}]
// callees: [{"address": "000f385c", "name": "ResourceCache_Ctor"}, {"address": "0000f258", "name": "S3dBase_Ctor"}, {"address": "0009f8bc", "name": "S3dFilePak_Ctor"}]
// refs: ["0x0000f258", "0x0009f8bc", "0x000f3494", "0x000f3534", "0x000f35c4", "0x000f385c", "0x000f3bf4<0x0015d900", "0x00155900", "0x0015d900<0x000f35c4"]


// ResManager allocation is 0x70 bytes; embedded s3dFilePak at +0x28 occupies the remaining 0x48
// bytes.

void * ResManager_Ctor(void *this)

{
  int i;
  ResourceCache *resManager;
  
  S3dBase_Ctor(this);
  *(undefined **)this = PTR_vtable_ResManager_functions_000f35c4;
  resManager = this;
  for (i = 3; resManager = resManager + 1, i != -1; i = i + -1) {
    ResourceCache_Ctor(resManager,0x100);
  }
  S3dFilePak_Ctor((s3dFilePak *)((int)this + 0x28));
  return this;
}


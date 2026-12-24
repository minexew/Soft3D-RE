// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000f3bf4
// Existing name: ResManager_Dtor
// Exact native signature: void * __stdcall ResManager_Dtor(void * this)
// Body: 0x000f3bf4..0x000f3d6f
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000e5390", "name": "ResManager_ClearCache"}, {"address": "000f3908", "name": "ResourceCache_Dtor"}, {"address": "0000efb8", "name": "S3dBase_Dtor"}, {"address": "0009fdf8", "name": "S3dFilePak_Close"}, {"address": "0009fa38", "name": "S3dFilePak_Dtor"}, {"address": "0013a18c", "name": "operator_delete"}]
// refs: ["0x0000efb8", "0x0009fa38", "0x0009fdf8", "0x000e5390", "0x000f3908", "0x000f3bf4<0x0015d900", "0x000f3c1c", "0x000f3c44", "0x000f3cf4", "0x000f3d3c", "0x000f3d70", "0x00155900", "0x0015d900<0x000f3d70"]


// WARNING: Removing unreachable block (ram,0x000f3d58)

void * ResManager_Dtor(void *this)

{
  void *local_2c;
  int local_20;
  
  *(undefined **)this = PTR_vtable_ResManager_functions_000f3d70;
  for (local_20 = 0; local_20 < 4; local_20 = local_20 + 1) {
    ResManager_ClearCache(this,local_20);
  }
  S3dFilePak_Close((s3dFilePak *)((int)this + 0x28));
  S3dFilePak_Dtor((s3dFilePak *)((int)this + 0x28));
  if (this != (void *)0xfffffff8) {
    local_2c = (void *)((int)this + 0x28);
    while ((void *)((int)this + 8) != local_2c) {
      local_2c = (void *)((int)local_2c + -8);
      ResourceCache_Dtor(local_2c);
    }
  }
  S3dBase_Dtor(this);
  return this;
}


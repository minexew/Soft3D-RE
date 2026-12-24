// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0000f0c0
// Existing name: Resource_Ctor
// Exact native signature: void * __stdcall Resource_Ctor(void * this)
// Body: 0x0000f0c0..0x0000f1af
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00114f6c", "name": "Animation_Ctor"}, {"address": "00114960", "name": "AudioData_Ctor"}, {"address": "0011490c", "name": "AudioData_CtorDuplicate"}, {"address": "000e7c14", "name": "ObjectRes_Ctor"}, {"address": "0000eea4", "name": "TextureRes_Ctor"}]
// callees: [{"address": "000a76dc", "name": "FillMemory"}, {"address": "0000f258", "name": "S3dBase_Ctor"}, {"address": "0000f21c", "name": "S3dIO_Ctor"}, {"address": "0000f1b4", "name": "S3dLog_Ctor"}]
// refs: ["0x0000f1b0", "0x0000f1b4", "0x0000f21c", "0x0000f258", "0x0000f490<0x0013af40", "0x000a76dc", "0x0013af40<0x0000f1b0"]


void * Resource_Ctor(void *this)

{
  S3dBase_Ctor(this);
  *(undefined **)this = PTR_vtable_Resource_functions_0000f1b0;
  S3dIO_Ctor((s3dIO *)((int)this + 8));
  S3dLog_Ctor((s3dLog *)((int)this + 0x14));
  FillMemory((void *)((int)this + 0x28),0,0x80);
  FillMemory((void *)((int)this + 0xa8),0,0x40);
  FillMemory((void *)((int)this + 0xe8),0,0x40);
  *(undefined4 *)((int)this + 0x128) = 0;
  return this;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0000f3d4
// Existing name: Resource_SetEngine
// Exact native signature: void __stdcall Resource_SetEngine(void * this, void * engine)
// Body: 0x0000f3d4..0x0000f41f
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0000f538", "name": "TextureRes_SetEngine"}]
// callees: [{"address": "0000f350", "name": "S3dBase_SetEngine"}, {"address": "0009b3ac", "name": "S3dLog_SetEngine"}]
// refs: ["0x0000f350", "0x0009b3ac"]


void Resource_SetEngine(void *this,void *engine)

{
  S3dBase_SetEngine((s3dBase *)((int)this + 8),engine);
  S3dLog_SetEngine((s3dLog *)((int)this + 0x14),engine);
  S3dBase_SetEngine(this,engine);
  return;
}


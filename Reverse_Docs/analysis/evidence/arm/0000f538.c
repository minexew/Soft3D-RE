// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0000f538
// Existing name: TextureRes_SetEngine
// Exact native signature: void __stdcall TextureRes_SetEngine(void * this, void * engine)
// Body: 0x0000f538..0x0000f573
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "0000f3d4", "name": "Resource_SetEngine"}, {"address": "0000f574", "name": "Resource_SetEngineHelper"}]
// refs: ["0x0000f3d4", "0x0000f574"]


// Verified TextureRes engine propagation.
// Calls embedded Texture SetEngine at +0x12c first, then Resource SetEngine. This is not a
// duplicate Resource-only implementation.

void TextureRes_SetEngine(void *this,void *engine)

{
  Resource_SetEngineHelper((s3dBase *)((int)this + 300),engine);
  Resource_SetEngine(this,engine);
  return;
}


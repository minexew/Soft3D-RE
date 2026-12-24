// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0000f500
// Existing name: TextureRes_LoadStx
// Exact native signature: int __stdcall TextureRes_LoadStx(void * this, wchar16 * entryName, s3dFilePak * filePak)
// Body: 0x0000f500..0x0000f537
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000d84a0", "name": "Texture_LoadStx"}]
// refs: ["0x000d84a0"]


int TextureRes_LoadStx(void *this,wchar16 *entryName,s3dFilePak *filePak)

{
  int iVar1;
  
  iVar1 = Texture_LoadStx((Texture *)((int)this + 300),entryName,filePak);
  return iVar1;
}


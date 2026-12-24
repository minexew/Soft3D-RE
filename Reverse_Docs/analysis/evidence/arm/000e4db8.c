// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e4db8
// Existing name: Resource_Initialize
// Exact native signature: int __stdcall Resource_Initialize(void * this, wchar16 * fileName, wchar16 * directory, s3dFilePak * filePak)
// Body: 0x000e4db8..0x000e4e77
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000e4e78", "name": "ResManager_GetResource"}]
// callees: [{"address": "00098bd4", "name": "CopyWideString"}, {"address": "00098ce0", "name": "WideStrcat"}, {"address": "00098b7c", "name": "WideStringLength"}]
// refs: ["0x00098b7c", "0x00098bd4", "0x00098ce0"]


// Verified Resource initialization.
// Copies directory/name/full path, writes NUL at name[length-4] to remove the four-character
// extension, then tail-dispatches virtual Load(fullPath,filePak). GetPath returns +0x28; name and
// directory are +0xa8/+0xe8.

int Resource_Initialize(void *this,wchar16 *fileName,wchar16 *directory,s3dFilePak *filePak)

{
  int iVar1;
  
  CopyWideString((wchar16 *)((int)this + 0xe8),directory);
  CopyWideString((wchar16 *)((int)this + 0xa8),fileName);
  CopyWideString((wchar16 *)((int)this + 0x28),directory);
  WideStrcat((short *)((int)this + 0x28),fileName);
  iVar1 = WideStringLength((wchar16 *)((int)this + 0xa8));
  *(undefined2 *)(iVar1 * 2 + 0xa0 + (int)this) = 0;
  iVar1 = (**(code **)(*(int *)this + 0xc))(this,(int)this + 0x28,filePak);
  return iVar1;
}


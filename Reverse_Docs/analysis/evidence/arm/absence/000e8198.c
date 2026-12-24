// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e8198
// Existing name: LoadSojResource
// Exact native signature: int __stdcall LoadSojResource(void * this, wchar16 * entryName, s3dFilePak * filePak)
// Body: 0x000e8198..0x000e8297
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000a7578", "name": "AllocateMemory"}, {"address": "000a764c", "name": "FreeMemory"}, {"address": "0000f298", "name": "NullLog"}, {"address": "000e829c", "name": "ParseSojModel"}, {"address": "000a0244", "name": "S3dFilePak_Read"}, {"address": "000a00e8", "name": "S3dFilePak_Seek"}, {"address": "0009fe60", "name": "S3dFilePak_Select"}, {"address": "000a01f0", "name": "S3dFilePak_Tell"}]
// refs: ["0x0000f298", "0x0009fe60", "0x000a00e8", "0x000a01f0", "0x000a0244", "0x000a7578", "0x000a764c", "0x000e81e0", "0x000e8214", "0x000e8238", "0x000e8284", "0x000e828c", "0x000e8298", "0x000e829c", "0x00154ac0", "0x0015cac0<0x000e8298"]


int LoadSojResource(void *this,wchar16 *entryName,s3dFilePak *filePak)

{
  int iVar1;
  void *destination;
  int local_2c;
  
  iVar1 = S3dFilePak_Select(filePak,entryName);
  if (iVar1 == 0) {
    S3dFilePak_Seek(filePak,0,2);
    iVar1 = S3dFilePak_Tell(filePak);
    if (iVar1 == -1) {
      local_2c = 8;
    }
    else {
      destination = AllocateMemory(iVar1);
      if (destination == (void *)0x0) {
        local_2c = 4;
      }
      else {
        S3dFilePak_Seek(filePak,0,0);
        S3dFilePak_Read(filePak,destination,iVar1);
        local_2c = ParseSojModel(this,destination);
        if (destination != (void *)0x0) {
          FreeMemory(destination);
        }
      }
    }
  }
  else {
    NullLog((wchar16 *)PTR_u_file__s_not_found__000e8298,entryName);
    local_2c = 3;
  }
  return local_2c;
}


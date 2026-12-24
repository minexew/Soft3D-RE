// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00115184
// Existing name: LoadSaiResource
// Exact native signature: int __stdcall LoadSaiResource(void * this, wchar16 * entryName, s3dFilePak * filePak)
// Body: 0x00115184..0x001152a3
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000a7578", "name": "AllocateMemory"}, {"address": "000a764c", "name": "FreeMemory"}, {"address": "0000f298", "name": "NullLog"}, {"address": "001152b0", "name": "ParseSaiAnimation"}, {"address": "000a0244", "name": "S3dFilePak_Read"}, {"address": "000a00e8", "name": "S3dFilePak_Seek"}, {"address": "0009fe60", "name": "S3dFilePak_Select"}, {"address": "000a01f0", "name": "S3dFilePak_Tell"}]
// refs: ["0x0000f298", "0x0009fe60", "0x000a00e8", "0x000a01f0", "0x000a0244", "0x000a7578", "0x000a764c", "0x001151d4", "0x00115214", "0x00115244", "0x00115290", "0x00115298", "0x001152a4", "0x001152a8", "0x001152ac", "0x001152b0", "0x00157bf0", "0x00157c30", "0x00157c7c", "0x0015fbf0<0x001152a4", "0x0015fc30<0x001152a8", "0x0015fc7c<0x001152ac"]


int LoadSaiResource(void *this,wchar16 *entryName,s3dFilePak *filePak)

{
  int bytes;
  void *destination;
  int local_30;
  
  local_30 = S3dFilePak_Select(filePak,entryName);
  if (local_30 == 0) {
    S3dFilePak_Seek(filePak,0,2);
    bytes = S3dFilePak_Tell(filePak);
    if (bytes == -1) {
      NullLog((wchar16 *)PTR_u_Load_Animation__s__ftell_return_E_001152a8,entryName);
      local_30 = 8;
    }
    else {
      destination = AllocateMemory(bytes);
      if (destination == (void *)0x0) {
        NullLog((wchar16 *)PTR_u_Load_Animation__s__memory_out__001152ac,entryName);
        local_30 = 4;
      }
      else {
        S3dFilePak_Seek(filePak,0,0);
        S3dFilePak_Read(filePak,destination,bytes);
        local_30 = ParseSaiAnimation(this,destination);
        if (destination != (void *)0x0) {
          FreeMemory(destination);
        }
      }
    }
  }
  else {
    NullLog((wchar16 *)PTR_u_Load_Animation__s__can_t_find__001152a4,entryName);
  }
  return local_30;
}


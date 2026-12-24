// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000f4ecc
// Existing name: LoadStrSdtResource
// Exact native signature: undefined __stdcall LoadStrSdtResource(void * param_1, wchar16 * param_2, s3dFilePak * param_3)
// Body: 0x000f4ecc..0x000f4fa7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0006ebc0", "name": "GameEngine_Init"}]
// callees: [{"address": "000a7578", "name": "AllocateMemory"}, {"address": "000a764c", "name": "FreeMemory"}, {"address": "0000f298", "name": "NullLog"}, {"address": "000f50a0", "name": "ParseStrSdtTable"}, {"address": "000a0244", "name": "S3dFilePak_Read"}, {"address": "000a00e8", "name": "S3dFilePak_Seek"}, {"address": "0009fe60", "name": "S3dFilePak_Select"}, {"address": "000a01f0", "name": "S3dFilePak_Tell"}]
// refs: ["0x0000f298", "0x0009fe60", "0x000a00e8", "0x000a01f0", "0x000a0244", "0x000a7578", "0x000a764c", "0x000f4f0c", "0x000f4f40", "0x000f4f6c", "0x000f4fa0", "0x000f4fa8", "0x000f4fac", "0x000f4fb0", "0x000f50a0", "0x001559c0", "0x00155a10", "0x00155a68", "0x0015d9c0<0x000f4fa8", "0x0015da10<0x000f4fac", "0x0015da68<0x000f4fb0"]


void LoadStrSdtResource(void *param_1,wchar16 *param_2,s3dFilePak *param_3)

{
  int iVar1;
  char *input;
  
  iVar1 = S3dFilePak_Select(param_3,param_2);
  if (iVar1 == 0) {
    S3dFilePak_Seek(param_3,0,2);
    iVar1 = S3dFilePak_Tell(param_3);
    if (iVar1 == -1) {
      NullLog((wchar16 *)PTR_u_str_CreateFromFile__s__ftell_re_000f4fac,param_2);
    }
    input = AllocateMemory(iVar1);
    if (input == (char *)0x0) {
      NullLog((wchar16 *)PTR_u_str_CreateFromFile__s__memory_o_000f4fb0,param_2);
    }
    S3dFilePak_Seek(param_3,0,0);
    S3dFilePak_Read(param_3,input,iVar1);
    ParseStrSdtTable(param_1,input);
    FreeMemory(input);
  }
  else {
    NullLog((wchar16 *)PTR_u_str_sdt_CreateFromPak__s__can_t_000f4fa8,param_2);
  }
  return;
}


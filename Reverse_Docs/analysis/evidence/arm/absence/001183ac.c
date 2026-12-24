// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x001183ac
// Existing name: InputFileStream_CtorDuplicate
// Exact native signature: InputFileStream * __stdcall InputFileStream_CtorDuplicate(InputFileStream * this, wchar16 * path, void * engine)
// Body: 0x001183ac..0x00118513
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000a7578", "name": "AllocateMemory"}, {"address": "000ab4a8", "name": "CloseIoFile"}, {"address": "00098bd4", "name": "CopyWideString"}, {"address": "00117b34", "name": "InputDataStream_CtorFromMemory"}, {"address": "000ac628", "name": "OpenIoFile"}, {"address": "000ab864", "name": "ReadIoFile"}, {"address": "000ab068", "name": "ResolveGamePath"}, {"address": "0000f350", "name": "S3dBase_SetEngine"}, {"address": "0000f21c", "name": "S3dIO_Ctor"}, {"address": "0000f004", "name": "S3dIO_Dtor"}, {"address": "000ab600", "name": "SeekIoFile"}, {"address": "000ab69c", "name": "TellIoFile"}]
// refs: ["0x0000f004", "0x0000f21c", "0x0000f350", "0x00098bd4", "0x000a7578", "0x000ab068", "0x000ab4a8", "0x000ab600", "0x000ab69c", "0x000ab864", "0x000ac628", "0x00117b34", "0x00118474", "0x001184dc", "0x00118514", "0x00118518", "0x00119f44<0x00160028", "0x00157ed0", "0x00158028", "0x0015fed0<0x00118518", "0x00160028<0x00118514"]


// Duplicate whole-file constructor: open rb, take file length as sentinel-inclusive size, read all
// bytes, and close immediately. It has the same initialization/failure states as the primary:
// nPosition is not written on any constructor path; open failure retains size=0 with buffer/cursor
// untouched; Tell failure stores and retains size=-1 (GetSize=-2). Buffer and cursor retain their
// prior storage contents, and no deterministic read result is asserted for those states.

InputFileStream * InputFileStream_CtorDuplicate(InputFileStream *this,wchar16 *path,void *engine)

{
  InputFileStream *pIVar1;
  uint uVar2;
  void *pvVar3;
  wchar16 awStack_b8 [64];
  s3dIO sStack_38;
  void *local_24;
  wchar16 *local_20;
  InputFileStream *local_1c;
  
  local_24 = engine;
  local_20 = path;
  local_1c = this;
  InputDataStream_CtorFromMemory((InputDataStream *)this,(void *)0x0,0);
  local_1c->pVtable = PTR_vtable_InputFileStream_functions_00118514;
  S3dIO_Ctor(&sStack_38);
  S3dBase_SetEngine(&sStack_38.base,local_24);
  CopyWideString(awStack_b8,local_20);
  ResolveGamePath(awStack_b8);
  uVar2 = OpenIoFile(&sStack_38,awStack_b8,(wchar16 *)PTR_DAT_00118518);
  if (uVar2 != 0) {
    SeekIoFile(&sStack_38,0,2);
    pIVar1 = local_1c;
    uVar2 = TellIoFile(&sStack_38);
    pIVar1->nSize = uVar2;
    if (local_1c->nSize == -1) {
      CloseIoFile(&sStack_38);
      S3dIO_Dtor(&sStack_38);
      return local_1c;
    }
    SeekIoFile(&sStack_38,0,0);
    pIVar1 = local_1c;
    pvVar3 = AllocateMemory(local_1c->nSize);
    pIVar1->pBuffer = pvVar3;
    ReadIoFile(&sStack_38,local_1c->pBuffer,local_1c->nSize);
    CloseIoFile(&sStack_38);
  }
  S3dIO_Dtor(&sStack_38);
  return local_1c;
}


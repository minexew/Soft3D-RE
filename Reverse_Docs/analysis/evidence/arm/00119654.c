// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00119654
// Existing name: OutputFileStream_CtorDuplicate
// Exact native signature: OutputFileStream * __stdcall OutputFileStream_CtorDuplicate(OutputFileStream * this, wchar16 * path, void * engine)
// Body: 0x00119654..0x001197bf
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "00098bd4", "name": "CopyWideString"}, {"address": "000ac628", "name": "OpenIoFile"}, {"address": "00119e68", "name": "OutputDataStream_CtorDefault"}, {"address": "000ab068", "name": "ResolveGamePath"}, {"address": "0000f21c", "name": "S3dIO_Ctor"}, {"address": "0013a2d4", "name": "operator_new"}]
// refs: ["0x0000f21c", "0x00098bd4", "0x000ab068", "0x000ac628", "0x001196bc", "0x00119774", "0x00119784", "0x001197b0", "0x001197c0", "0x001197c4", "0x00119adc<0x0015fee8", "0x00119e68", "0x0013a2d4", "0x00157ed8", "0x00157ee8", "0x0015fed8<0x001197c4", "0x0015fee8<0x001197c0"]


// Duplicate output-file constructor; open wb and retain an s3dIO owner for explicit Flush.

OutputFileStream * OutputFileStream_CtorDuplicate(OutputFileStream *this,wchar16 *path,void *engine)

{
  OutputFileStream *pOVar1;
  s3dIO *this_00;
  uint uVar2;
  wchar16 awStack_a8 [66];
  void *local_24;
  wchar16 *local_20;
  OutputFileStream *local_1c;
  
  local_24 = engine;
  local_20 = path;
  local_1c = this;
  OutputDataStream_CtorDefault((OutputDataStream *)this);
  pOVar1 = local_1c;
  local_1c->pVtable = PTR_vtable_OutputFileStream_functions_001197c0;
  this_00 = operator_new(0xc);
  if (this_00 != (s3dIO *)0x0) {
    S3dIO_Ctor(this_00);
  }
  pOVar1->pFile = this_00;
  (**(code **)((local_1c->pFile->base).vtable + 8))(local_1c->pFile,local_24);
  CopyWideString(awStack_a8,local_20);
  ResolveGamePath(awStack_a8);
  uVar2 = OpenIoFile(local_1c->pFile,awStack_a8,(wchar16 *)PTR_DAT_001197c4);
  if (uVar2 == 0) {
    local_1c->nOpen = 0;
    if (local_1c->pFile != (s3dIO *)0x0) {
      if (local_1c->pFile != (s3dIO *)0x0) {
        (**(code **)((local_1c->pFile->base).vtable + 4))(local_1c->pFile);
      }
      local_1c->pFile = (s3dIO *)0x0;
    }
  }
  else {
    local_1c->nOpen = 1;
  }
  return local_1c;
}


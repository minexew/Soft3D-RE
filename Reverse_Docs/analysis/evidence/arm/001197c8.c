// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x001197c8
// Existing name: OutputFileStream_Ctor
// Exact native signature: OutputFileStream * __stdcall OutputFileStream_Ctor(OutputFileStream * this, wchar16 * path, void * engine)
// Body: 0x001197c8..0x00119933
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0002ff34", "name": "Scene_SaveSave"}]
// callees: [{"address": "00098bd4", "name": "CopyWideString"}, {"address": "000ac628", "name": "OpenIoFile"}, {"address": "00119e68", "name": "OutputDataStream_CtorDefault"}, {"address": "000ab068", "name": "ResolveGamePath"}, {"address": "0000f21c", "name": "S3dIO_Ctor"}, {"address": "0013a2d4", "name": "operator_new"}]
// refs: ["0x0000f21c", "0x00098bd4", "0x000ab068", "0x000ac628", "0x00119830", "0x001198e8", "0x001198f8", "0x00119924", "0x00119934", "0x00119938", "0x00119adc<0x0015fee8", "0x00119e68", "0x0013a2d4", "0x00157ed8", "0x00157ee8", "0x0015fed8<0x00119938", "0x0015fee8<0x00119934"]


// Verified OutputFileStream constructor body.
// Full ordinary body ends at 0x00119933. The former SoundInstance_StopFragment/FUN_001198e4 entries
// were false interior functions. IO is allocated even when wb open fails; open flag at +0x18
// records the result.

OutputFileStream * OutputFileStream_Ctor(OutputFileStream *this,wchar16 *path,void *engine)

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
  local_1c->pVtable = PTR_vtable_OutputFileStream_functions_00119934;
  this_00 = operator_new(0xc);
  if (this_00 != (s3dIO *)0x0) {
    S3dIO_Ctor(this_00);
  }
  pOVar1->pFile = this_00;
  (**(code **)((local_1c->pFile->base).vtable + 8))(local_1c->pFile,local_24);
  CopyWideString(awStack_a8,local_20);
  ResolveGamePath(awStack_a8);
  uVar2 = OpenIoFile(local_1c->pFile,awStack_a8,(wchar16 *)PTR_DAT_00119938);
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


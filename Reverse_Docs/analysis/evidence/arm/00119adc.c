// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00119adc
// Existing name: OutputFileStream_Dtor
// Exact native signature: OutputFileStream * __stdcall OutputFileStream_Dtor(OutputFileStream * this)
// Body: 0x00119adc..0x00119bcb
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0002ff34", "name": "Scene_SaveSave"}]
// callees: [{"address": "000ab4a8", "name": "CloseIoFile"}, {"address": "00119e14", "name": "OutputDataStream_DtorHelper"}, {"address": "0013a18c", "name": "operator_delete"}]
// refs: ["0x000ab4a8", "0x00119adc<0x0015fee8", "0x00119b6c", "0x00119b98", "0x00119bcc", "0x00119e14", "0x00157ee8", "0x0015fee8<0x00119bcc"]


// WARNING: Removing unreachable block (ram,0x00119bb4)
// Close and delete the file owner when open, then destroy the output data stream. Does not
// implicitly flush.

OutputFileStream * OutputFileStream_Dtor(OutputFileStream *this)

{
  this->pVtable = PTR_vtable_OutputFileStream_functions_00119bcc;
  if (((this->pFile != (s3dIO *)0x0) && (this->nOpen != 0)) &&
     (CloseIoFile(this->pFile), this->pFile != (s3dIO *)0x0)) {
    if (this->pFile != (s3dIO *)0x0) {
      (**(code **)((this->pFile->base).vtable + 4))(this->pFile);
    }
    this->pFile = (s3dIO *)0x0;
  }
  OutputDataStream_DtorHelper((OutputDataStream *)this);
  return this;
}


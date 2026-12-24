// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0009fb08
// Existing name: S3dFilePak_DeletingDtor
// Exact native signature: s3dFilePak * __stdcall S3dFilePak_DeletingDtor(s3dFilePak * this)
// Body: 0x0009fb08..0x0009fbd3
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "0000efb8", "name": "S3dBase_Dtor"}, {"address": "0009fdf8", "name": "S3dFilePak_Close"}, {"address": "0000f004", "name": "S3dIO_Dtor"}, {"address": "0000f05c", "name": "S3dLog_Dtor"}, {"address": "0013a18c", "name": "operator_delete"}]
// refs: ["0x0000efb8", "0x0000f004", "0x0000f05c", "0x0009fa38<0x00146620", "0x0009fbd4", "0x0009fdf8", "0x0013a18c", "0x0013e620", "0x00146620<0x0009fbd4"]


s3dFilePak * S3dFilePak_DeletingDtor(s3dFilePak *this)

{
  (this->base).vtable = PTR_vtable_s3dFilePak_functions_0009fbd4;
  S3dFilePak_Close(this);
  S3dLog_Dtor(&this->log);
  S3dIO_Dtor(&this->file);
  S3dBase_Dtor(&this->base);
  operator_delete(this);
  return this;
}


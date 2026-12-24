// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0000f490
// Existing name: Resource_VtableDtor
// Exact native signature: s3dBase * __stdcall Resource_VtableDtor(s3dBase * param_1)
// Body: 0x0000f490..0x0000f4fb
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "0000efb8", "name": "S3dBase_Dtor"}, {"address": "0000f004", "name": "S3dIO_Dtor"}, {"address": "0000f05c", "name": "S3dLog_Dtor"}, {"address": "0013a18c", "name": "operator_delete"}]
// refs: ["0x0000efb8", "0x0000f004", "0x0000f05c", "0x0000f490<0x0013af40", "0x0000f4fc", "0x0013af40<0x0000f4fc"]


// WARNING: Removing unreachable block (ram,0x0000f4e4)

s3dBase * Resource_VtableDtor(s3dBase *param_1)

{
  param_1->vtable = PTR_vtable_Resource_functions_0000f4fc;
  S3dLog_Dtor((s3dLog *)&param_1[2].engine);
  S3dIO_Dtor((s3dIO *)(param_1 + 1));
  S3dBase_Dtor(param_1);
  return param_1;
}


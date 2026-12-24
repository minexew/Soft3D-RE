// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0000ef0c
// Existing name: Resource_Dtor
// Exact native signature: s3dBase * __stdcall Resource_Dtor(s3dBase * param_1)
// Body: 0x0000ef0c..0x0000efb3
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00115104", "name": "Animation_DeletingDtor"}, {"address": "00115084", "name": "Animation_Dtor"}, {"address": "00114ab0", "name": "AudioData_DeletingDtor"}, {"address": "00114a30", "name": "AudioData_Dtor"}, {"address": "000e7fe0", "name": "ObjectRes_DeletingDtor"}, {"address": "000e7e28", "name": "ObjectRes_Dtor"}, {"address": "0000f92c", "name": "TextureRes_DeletingDtor"}, {"address": "0000f8a8", "name": "TextureRes_Dtor"}]
// callees: [{"address": "0000efb8", "name": "S3dBase_Dtor"}, {"address": "0000f004", "name": "S3dIO_Dtor"}, {"address": "0000f05c", "name": "S3dLog_Dtor"}, {"address": "0013a18c", "name": "operator_delete"}]
// refs: ["0x0000efb4", "0x0000efb8", "0x0000f004", "0x0000f05c", "0x0000f490<0x0013af40", "0x0013af40<0x0000efb4"]


// WARNING: Removing unreachable block (ram,0x0000ef9c)

s3dBase * Resource_Dtor(s3dBase *param_1)

{
  param_1->vtable = PTR_vtable_Resource_functions_0000efb4;
  S3dLog_Dtor((s3dLog *)&param_1[2].engine);
  S3dIO_Dtor((s3dIO *)(param_1 + 1));
  S3dBase_Dtor(param_1);
  return param_1;
}


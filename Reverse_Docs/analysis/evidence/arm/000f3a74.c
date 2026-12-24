// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000f3a74
// Existing name: ResManager_DeletingDtor
// Exact native signature: s3dBase * __stdcall ResManager_DeletingDtor(s3dBase * param_1)
// Body: 0x000f3a74..0x000f3bef
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000e5390", "name": "ResManager_ClearCache"}, {"address": "000f3908", "name": "ResourceCache_Dtor"}, {"address": "0000efb8", "name": "S3dBase_Dtor"}, {"address": "0009fdf8", "name": "S3dFilePak_Close"}, {"address": "0009fa38", "name": "S3dFilePak_Dtor"}, {"address": "0013a18c", "name": "operator_delete"}]
// refs: ["0x0000efb8", "0x0009fa38", "0x0009fdf8", "0x000e5390", "0x000f3908", "0x000f3a9c", "0x000f3ac4", "0x000f3b74", "0x000f3bbc", "0x000f3bf0", "0x000f3bf4<0x0015d900", "0x0013a18c", "0x00155900", "0x0015d900<0x000f3bf0"]


s3dBase * ResManager_DeletingDtor(s3dBase *param_1)

{
  s3dBase *local_2c;
  int local_20;
  
  param_1->vtable = PTR_vtable_ResManager_functions_000f3bf0;
  for (local_20 = 0; local_20 < 4; local_20 = local_20 + 1) {
    ResManager_ClearCache(param_1,local_20);
  }
  S3dFilePak_Close((s3dFilePak *)(param_1 + 5));
  S3dFilePak_Dtor((s3dFilePak *)(param_1 + 5));
  if (param_1 != (s3dBase *)0xfffffff8) {
    local_2c = param_1 + 5;
    while (param_1 + 1 != local_2c) {
      local_2c = local_2c + -1;
      ResourceCache_Dtor(local_2c);
    }
  }
  S3dBase_Dtor(param_1);
  operator_delete(param_1);
  return param_1;
}


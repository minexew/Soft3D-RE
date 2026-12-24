// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000ab69c
// Existing name: TellIoFile
// Exact native signature: uint __stdcall TellIoFile(s3dIO * file)
// Body: 0x000ab69c..0x000ab6eb
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0006f39c", "name": "GameEngine_LoadConfigSdt"}, {"address": "0009ebac", "name": "ImageLoader_LoadTGA"}, {"address": "0011851c", "name": "InputFileStream_Ctor"}, {"address": "001183ac", "name": "InputFileStream_CtorDuplicate"}, {"address": "0009fbd8", "name": "S3dFilePak_Open"}, {"address": "00135268", "name": "SimpleScript_LoadArchive"}, {"address": "000df2c0", "name": "StringManager_LoadSbnFontFromFile"}, {"address": "000d85d4", "name": "Texture_LoadStxFile"}]
// callees: [{"address": "0013a0b4", "name": "RFile::Seek"}]
// refs: ["0x0013a0b4"]


uint TellIoFile(s3dIO *file)

{
  uint local_1c;
  undefined *local_18;
  s3dIO *local_14;
  
  local_18 = file->platformFile;
  local_1c = 0;
  local_14 = file;
  RFile__Seek(local_18 + 4,2,&local_1c);
  return local_1c;
}


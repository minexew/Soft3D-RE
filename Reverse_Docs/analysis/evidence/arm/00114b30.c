// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00114b30
// Existing name: LoadSauResource
// Exact native signature: int __stdcall LoadSauResource(void * audioData, short * entryName, s3dFilePak * filePak)
// Body: 0x00114b30..0x00114cd7
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "00114ce0", "name": "DecodeSauAdpcm"}, {"address": "000a76dc", "name": "FillMemory"}, {"address": "0000f298", "name": "NullLog"}, {"address": "000a0244", "name": "S3dFilePak_Read"}, {"address": "000a00e8", "name": "S3dFilePak_Seek"}, {"address": "0009fe60", "name": "S3dFilePak_Select"}, {"address": "000a01f0", "name": "S3dFilePak_Tell"}, {"address": "0013a08c", "name": "operator_delete_array"}, {"address": "00139f4c", "name": "operator_new_array"}]
// refs: ["0x0000f298", "0x0009fe60", "0x000a00e8", "0x000a01f0", "0x000a0244", "0x000a76dc", "0x00114b80", "0x00114bec", "0x00114c44", "0x00114c4c", "0x00114c64", "0x00114cbc", "0x00114cc4", "0x00114ccc", "0x00114cd8", "0x00114cdc", "0x00114ce0", "0x00139f4c", "0x0013a08c", "0x001578f8", "0x00157924", "0x0015f8f8<0x00114cd8", "0x0015f924<0x00114cdc"]


// Verified SAU resource loading and ownership.
// Sample count=compressedBytes*2. Reads complete compressed entry, allocates/zeroes count*2 PCM
// bytes, decodes, frees compressed input, and returns selection/memory status. No decoded tail or
// sample-rate/channel field exists.

int LoadSauResource(void *audioData,short *entryName,s3dFilePak *filePak)

{
  uint size;
  uint8_t *compressed;
  void *pvVar1;
  int local_34;
  
  local_34 = S3dFilePak_Select(filePak,entryName);
  if (local_34 == 0) {
    S3dFilePak_Seek(filePak,0,2);
    size = S3dFilePak_Tell(filePak);
    *(uint *)((int)audioData + 300) = size << 1;
    S3dFilePak_Seek(filePak,0,0);
    compressed = operator_new_array(size);
    if (compressed == (uint8_t *)0x0) {
      NullLog((wchar16 *)PTR_u_memory_out__s_00114cdc,entryName);
      local_34 = 4;
    }
    else {
      S3dFilePak_Read(filePak,compressed,size);
      pvVar1 = operator_new_array(*(int *)((int)audioData + 300) << 1);
      *(void **)((int)audioData + 0x130) = pvVar1;
      if (*(int *)((int)audioData + 0x130) == 0) {
        if ((compressed != (uint8_t *)0x0) && (compressed != (uint8_t *)0x0)) {
          operator_delete_array(compressed);
        }
        NullLog((wchar16 *)PTR_u_memory_out__s_00114cdc,entryName);
        local_34 = 4;
      }
      else {
        FillMemory(*(void **)((int)audioData + 0x130),0,*(int *)((int)audioData + 300) << 1);
        DecodeSauAdpcm(audioData,compressed,size,*(int16_t **)((int)audioData + 0x130));
        if ((compressed != (uint8_t *)0x0) && (compressed != (uint8_t *)0x0)) {
          operator_delete_array(compressed);
        }
        local_34 = 0;
      }
    }
  }
  else {
    NullLog((wchar16 *)PTR_u_open_file_error__s_00114cd8,entryName);
  }
  return local_34;
}


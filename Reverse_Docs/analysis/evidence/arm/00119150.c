// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00119150
// Existing name: OutputStream_WriteWideString
// Exact native signature: int __stdcall OutputStream_WriteWideString(OutputStream * this, wchar16 * value)
// Body: 0x00119150..0x001191e7
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000828a0", "name": "Breakable_SaveState"}, {"address": "0003fa1c", "name": "Pickable_SaveState"}, {"address": "00032544", "name": "Pushable_SaveState"}, {"address": "0002ff34", "name": "Scene_SaveSave"}, {"address": "0003261c", "name": "Things_SaveState"}, {"address": "000263b8", "name": "VisUnit_SaveState"}]
// callees: [{"address": "00118a2c", "name": "OutputStream_Write"}, {"address": "00118eb8", "name": "OutputStream_WriteInt16BE"}, {"address": "00098b7c", "name": "WideStringLength"}]
// refs: ["0x00098b7c", "0x00118a2c", "0x00118eb8", "0x00119180", "0x001191c0", "0x001191dc"]


// Write UTF-16 byte count as big-endian int16, then raw host-order UTF-16 bytes without a
// terminating code unit. Null returns S3D_PARAM.

int OutputStream_WriteWideString(OutputStream *this,wchar16 *value)

{
  short value_00;
  int iVar1;
  int local_24;
  
  if (value == (wchar16 *)0x0) {
    local_24 = 2;
  }
  else {
    iVar1 = WideStringLength(value);
    value_00 = (short)(iVar1 << 1);
    local_24 = OutputStream_WriteInt16BE(this,value_00);
    if (local_24 == 0) {
      OutputStream_Write(this,value,(int)value_00);
      local_24 = 0;
    }
  }
  return local_24;
}


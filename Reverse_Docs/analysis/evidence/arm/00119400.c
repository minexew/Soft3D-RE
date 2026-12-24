// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00119400
// Existing name: OutputStream_WriteVec3BE
// Exact native signature: int __stdcall OutputStream_WriteVec3BE(OutputStream * this, Vec3 * value)
// Body: 0x00119400..0x001194cb
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00078940", "name": "CameraTrigger_SaveState"}, {"address": "00076518", "name": "DoorTrigger_SaveState"}, {"address": "000267a0", "name": "GameUnit_SaveState"}, {"address": "00054e98", "name": "HideTrigger_SaveState"}, {"address": "00052fb0", "name": "LightTrigger_SaveState"}, {"address": "00047cdc", "name": "MyGameUnitMgr_SaveState"}, {"address": "001195d0", "name": "OutputStream_WriteBoundsBE"}, {"address": "0003d4f4", "name": "Player_SaveState"}, {"address": "000948c0", "name": "TalkTrigger_SaveState"}, {"address": "00026b24", "name": "Trap_SaveState"}, {"address": "000263b8", "name": "VisUnit_SaveState"}]
// callees: [{"address": "001191e8", "name": "OutputStream_WriteFixedBE"}]
// refs: ["0x001191e8", "0x00119448", "0x00119480", "0x001194b8"]


// Write three big-endian fixed-point components and stop on the first error.

int OutputStream_WriteVec3BE(OutputStream *this,Vec3 *value)

{
  int local_20;
  
  local_20 = OutputStream_WriteFixedBE(this,value->nX);
  if (((local_20 == 0) && (local_20 = OutputStream_WriteFixedBE(this,value->nY), local_20 == 0)) &&
     (local_20 = OutputStream_WriteFixedBE(this,value->nZ), local_20 == 0)) {
    local_20 = 0;
  }
  return local_20;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00118190
// Existing name: InputStream_ReadVec3BE
// Exact native signature: int __stdcall InputStream_ReadVec3BE(InputStream * this, Vec3 * value)
// Body: 0x00118190..0x00118243
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00078a28", "name": "CameraTrigger_LoadState"}, {"address": "000765cc", "name": "DoorTrigger_LoadState"}, {"address": "00026334", "name": "GameUnit_LoadState"}, {"address": "00054f2c", "name": "HideTrigger_LoadState"}, {"address": "00118328", "name": "InputStream_ReadBoundsBE"}, {"address": "00053000", "name": "LightTrigger_LoadState"}, {"address": "00048314", "name": "MyGameUnitMgr_LoadUnitState"}, {"address": "0003d278", "name": "Player_LoadState"}, {"address": "00094a68", "name": "TalkTrigger_LoadState"}, {"address": "00026b64", "name": "Trap_LoadState"}, {"address": "00025eac", "name": "VisUnit_LoadState"}]
// callees: [{"address": "0011800c", "name": "InputStream_ReadFixedBE"}]
// refs: ["0x0011800c", "0x001181d0", "0x00118200", "0x00118230"]


// Read three big-endian fixed-point components and stop on the first error.

int InputStream_ReadVec3BE(InputStream *this,Vec3 *value)

{
  int local_20;
  
  local_20 = InputStream_ReadFixedBE(this,&value->nX);
  if (((local_20 == 0) && (local_20 = InputStream_ReadFixedBE(this,&value->nY), local_20 == 0)) &&
     (local_20 = InputStream_ReadFixedBE(this,&value->nZ), local_20 == 0)) {
    local_20 = 0;
  }
  return local_20;
}


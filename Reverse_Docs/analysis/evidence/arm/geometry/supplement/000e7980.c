// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e7980
// Existing name: Vec4_FromVec3
// Exact native signature: undefined4 * __stdcall Vec4_FromVec3(undefined4 * param_1, undefined4 * param_2)
// Body: 0x000e7980..0x000e7a33
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 230, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:230", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00128f50", "name": "FixedVec3_Project"}, {"address": "000e6238", "name": "PhysicUnit_UpdateShadow"}]
// callees: [{"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "00011348", "name": "Fixed_Zero"}]
// refs: ["0x00010d60", "0x00010d98", "0x00011348"]


// Vec4 from Vec3 conversion. Zero-initializes all four words, copies xyz, then stores w=0. It does
// not produce homogeneous w=1.

undefined4 * Vec4_FromVec3(undefined4 *param_1,undefined4 *param_2)

{
  undefined4 uStack_1c;
  undefined4 *local_18;
  undefined4 *local_14;
  
  local_18 = param_2;
  local_14 = param_1;
  Fixed_Zero(param_1);
  Fixed_Zero(local_14 + 1);
  Fixed_Zero(local_14 + 2);
  Fixed_Zero(local_14 + 3);
  Fixed_Copy(local_14,local_18);
  Fixed_Copy(local_14 + 1,local_18 + 1);
  Fixed_Copy(local_14 + 2,local_18 + 2);
  Fixed_Set(&uStack_1c,0);
  Fixed_Copy(local_14 + 3,&uStack_1c);
  return local_14;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00126968
// Existing name: ObjectBounds_Invalid
// Exact native signature: void __stdcall ObjectBounds_Invalid(ObjectBounds * output)
// Body: 0x00126968..0x00126a1f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0008cdd4", "name": "BullyDay3_TestAttackHit"}, {"address": "00025af0", "name": "BullyDay5_TestAttackHit"}, {"address": "00081f68", "name": "Bully_TestAttackHit"}, {"address": "00074dc8", "name": "Enemy_TestAttackHit"}, {"address": "0001c18c", "name": "Lord_TestAttackHit"}, {"address": "0001ce80", "name": "Lord_UpdateLeap"}, {"address": "0012d5cc", "name": "PointCloud_GetBounds"}, {"address": "00027420", "name": "Sword_Ctor"}, {"address": "00027228", "name": "Sword_CtorAlt"}, {"address": "000289c8", "name": "Sword_UpdateHitBounds"}, {"address": "000134ec", "name": "Victor_TestAttackHit"}]
// callees: [{"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}]
// refs: ["0x00010d60", "0x00010d98", "0x000f0000"]


// ObjectBounds invalid sentinel. Literal builds at 0x0012697c/0x001269c8 produce
// minimum=(+0x270f0000)*3 and maximum=(-0x270f0000)*3, not INT32_MAX/MIN.

void ObjectBounds_Invalid(ObjectBounds *output)

{
  undefined4 *puVar1;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  ObjectBounds *local_14;
  
  local_14 = output;
  Fixed_Set(&uStack_18,0x270f0000);
  puVar1 = Fixed_Copy(&(local_14->minimum).nZ,&uStack_18);
  puVar1 = Fixed_Copy(&(local_14->minimum).nY,puVar1);
  Fixed_Copy((undefined4 *)local_14,puVar1);
  Fixed_Set(&uStack_1c,0xd8f10000);
  puVar1 = Fixed_Copy(&(local_14->maximum).nZ,&uStack_1c);
  puVar1 = Fixed_Copy(&(local_14->maximum).nY,puVar1);
  Fixed_Copy(&(local_14->maximum).nX,puVar1);
  return;
}


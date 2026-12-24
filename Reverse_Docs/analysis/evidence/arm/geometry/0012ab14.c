// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0012ab14
// Existing name: FixedVec3_Slide
// Exact native signature: void __stdcall FixedVec3_Slide(Vec3 * output, Vec3 * value, Vec3 * normal)
// Body: 0x0012ab14..0x0012ac37
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000e6b78", "name": "PhysicUnit_MoveSlide"}, {"address": "000e64b8", "name": "PhysicUnit_Update"}]
// callees: [{"address": "00011158", "name": "FixedMultiply"}, {"address": "00011608", "name": "FixedSubtract"}, {"address": "00127e84", "name": "FixedVec3_Dot"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}]
// refs: ["0x00010000", "0x00010d60", "0x00010d98", "0x00011158", "0x00011608", "0x00127e84"]


// Slide. value-normal*(dot(value,normal)*0x1028f), preserving exact non-unit 0x1028f factor.

void FixedVec3_Slide(Vec3 *output,Vec3 *value,Vec3 *normal)

{
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int iStack_30;
  int local_2c;
  int local_28;
  Vec3 *local_24;
  Vec3 *local_20;
  Vec3 *local_1c;
  
  local_24 = normal;
  local_20 = value;
  local_1c = output;
  local_2c = FixedVec3_Dot(value,normal);
  Fixed_Set(&iStack_30,0x1028f);
  local_28 = FixedMultiply(&local_2c,&iStack_30);
  local_38 = FixedMultiply(&local_24->nX,&local_28);
  local_34 = FixedSubtract(&local_20->nX,&local_38);
  Fixed_Copy(&local_1c->nX,&local_34);
  local_40 = FixedMultiply(&local_24->nY,&local_28);
  local_3c = FixedSubtract(&local_20->nY,&local_40);
  Fixed_Copy(&local_1c->nY,&local_3c);
  local_48 = FixedMultiply(&local_24->nZ,&local_28);
  local_44 = FixedSubtract(&local_20->nZ,&local_48);
  Fixed_Copy(&local_1c->nZ,&local_44);
  return;
}


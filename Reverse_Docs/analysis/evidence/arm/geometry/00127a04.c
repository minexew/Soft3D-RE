// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00127a04
// Existing name: FixedVec3_Length
// Exact native signature: int __stdcall FixedVec3_Length(Vec3 * value)
// Body: 0x00127a04..0x00127b8f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000fe2cc", "name": "Bsp_GetLightIntensity"}, {"address": "0007fad4", "name": "CameraController_ClipCamera"}, {"address": "00078e7c", "name": "CameraController_GetTargetDistance"}, {"address": "00080978", "name": "CameraController_MoveCamera"}, {"address": "0007cc44", "name": "CameraController_StartPath"}, {"address": "0007a1ac", "name": "CameraController_Update"}, {"address": "0007ec08", "name": "CameraController_UpdatePath"}, {"address": "00086288", "name": "CameraPathCollection_RebuildTiming"}, {"address": "00086fd8", "name": "CameraPathCollection_SetPoint"}, {"address": "00129a0c", "name": "FixedVec3_DistanceToRay"}, {"address": "000e6b78", "name": "PhysicUnit_MoveSlide"}, {"address": "0012d470", "name": "PointCloud_GetArea"}, {"address": "0012fb18", "name": "PointCloud_Validate"}, {"address": "000118c0", "name": "VisUnit_SetAxisX"}, {"address": "00011868", "name": "VisUnit_SetAxisY"}, {"address": "00011810", "name": "VisUnit_SetAxisZ"}]
// callees: [{"address": "0001155c", "name": "FixedAbs"}, {"address": "000111e4", "name": "FixedAdd"}, {"address": "0001151c", "name": "FixedGreater"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "000e7a88", "name": "FixedShiftLeft"}, {"address": "00011230", "name": "FixedShiftRight"}, {"address": "00061c6c", "name": "FixedSqrtFromPointer"}, {"address": "00010d98", "name": "Fixed_Set"}]
// refs: ["0x00010d98", "0x00011158", "0x000111e4", "0x00011230", "0x0001151c", "0x0001155c", "0x00061c6c", "0x000e7a88", "0x00127a8c", "0x00127ac0"]


// FixedVec3 length. Wrapped abs-sum drives signed threshold >0xb50000 loop with shift+=2; shifts
// input right, uses separate square/add and FixedSqrt, then shifts result left. Bug-for-bug:
// wrapped positive abs-sum >0x6a000000 is nonterminating after the doubling threshold wraps through
// zero.

int FixedVec3_Length(Vec3 *value)

{
  bool bVar1;
  int iVar2;
  int32_t local_60 [2];
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int32_t local_48;
  int local_44;
  int local_40;
  int local_3c;
  uint local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  Vec3 *local_1c;
  
  local_1c = value;
  local_28 = FixedAbs(&value->nX);
  local_2c = FixedAbs(&local_1c->nY);
  local_24 = FixedAdd(&local_28,&local_2c);
  local_30 = FixedAbs(&local_1c->nZ);
  local_20 = FixedAdd(&local_24,&local_30);
  Fixed_Set(&local_34,0xb50000);
  local_38 = 0;
  while (bVar1 = FixedGreater(&local_20,&local_34), bVar1) {
    local_34 = local_34 << 1;
    local_38 = local_38 + 2;
  }
  local_3c = FixedShiftRight(&local_1c->nX,local_38);
  local_40 = FixedShiftRight(&local_1c->nY,local_38);
  local_44 = FixedShiftRight(&local_1c->nZ,local_38);
  local_50 = FixedMultiply(&local_3c,&local_3c);
  local_54 = FixedMultiply(&local_40,&local_40);
  local_4c = FixedAdd(&local_50,&local_54);
  local_58 = FixedMultiply(&local_44,&local_44);
  local_48 = FixedAdd(&local_4c,&local_58);
  local_60[0] = FixedSqrtFromPointer(&local_48);
  iVar2 = FixedShiftLeft(local_60,local_38);
  return iVar2;
}


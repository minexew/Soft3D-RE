// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00127b90
// Existing name: FixedVec3_Normalize
// Exact native signature: Vec3 * __stdcall FixedVec3_Normalize(Vec3 * output, Vec3 * value)
// Body: 0x00127b90..0x00127e83
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0008ae18", "name": "ActTrigger_Update"}, {"address": "0008e084", "name": "BullyDay3_UpdateQte"}, {"address": "0002558c", "name": "BullyDay5_UpdateThrow"}, {"address": "0007fad4", "name": "CameraController_ClipCamera"}, {"address": "00079e38", "name": "CameraController_ConfigureOrbit"}, {"address": "00078e2c", "name": "CameraController_GetForward"}, {"address": "00080978", "name": "CameraController_MoveCamera"}, {"address": "0007b608", "name": "CameraController_Reset"}, {"address": "0007c5c0", "name": "CameraController_SetFirstPersonMode"}, {"address": "0007cc44", "name": "CameraController_StartPath"}, {"address": "0007a1ac", "name": "CameraController_Update"}, {"address": "0007e2f0", "name": "CameraController_UpdateFirstPerson"}, {"address": "0007e6c8", "name": "CameraController_UpdateFreeLook"}, {"address": "0007e040", "name": "CameraController_UpdateOffsetFollow"}, {"address": "0007dd9c", "name": "CameraController_UpdateOrbitFollow"}, {"address": "0007ec08", "name": "CameraController_UpdatePath"}, {"address": "00086fd8", "name": "CameraPathCollection_SetPoint"}, {"address": "000e1d2c", "name": "CameraSpot_ComputeRotation"}, {"address": "00076c94", "name": "Creature_NavigateTo"}, {"address": "00074300", "name": "Enemy_UpdatePerception"}, {"address": "0009292c", "name": "FatMaid_UpdateThrow"}, {"address": "0012116c", "name": "FixedMat4_LookAt"}, {"address": "000660b4", "name": "GameSI_SetCameraMode"}, {"address": "0001e784", "name": "Kate_Update"}, {"address": "00052d04", "name": "LightTrigger_Update"}, {"address": "00017b04", "name": "Lord_UpdateEncounter"}, {"address": "001214b8", "name": "Matrix4_LookAtNegativeZ"}, {"address": "000ea5a0", "name": "Object_RotateEuler"}, {"address": "000ea240", "name": "Object_RotateX"}, {"address": "000ea360", "name": "Object_RotateY"}, {"address": "000ea480", "name": "Object_RotateZ"}, {"address": "000e6b78", "name": "PhysicUnit_MoveSlide"}, {"address": "000e6238", "name": "PhysicUnit_UpdateShadow"}, {"address": "000b5490", "name": "Plane_SetFromPointNormal"}, {"address": "00035e88", "name": "PlayerStateSet_CPush_Update"}, {"address": "0003315c", "name": "PlayerStateSet_CRun_Update"}, {"address": "0003ba0c", "name": "Player_SelectAttackTarget"}, {"address": "00039860", "name": "Player_UpdateMovementInput"}, {"address": "0012d3bc", "name": "PointCloud_GetPlane"}, {"address": "0012d75c", "name": "PointCloud_Optimize"}, {"address": "0012fb18", "name": "PointCloud_Validate"}, {"address": "00124118", "name": "Ray_Normalize"}, {"address": "000f1584", "name": "S3dEngine_ctor"}, {"address": "0002ca50", "name": "Scene_BeginMapLoad"}, {"address": "0002bffc", "name": "Scene_InitRendering"}, {"address": "000289c8", "name": "Sword_UpdateHitBounds"}, {"address": "000dbf90", "name": "Things_MoveTowards"}, {"address": "000d98c0", "name": "VisUnit_SetDirection"}]
// callees: [{"address": "0001155c", "name": "FixedAbs"}, {"address": "000111e4", "name": "FixedAdd"}, {"address": "0001151c", "name": "FixedGreater"}, {"address": "001279d0", "name": "FixedInverseSqrtDuplicate"}, {"address": "0001de6c", "name": "FixedLess"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "00013cdc", "name": "FixedMultiplyAssign"}, {"address": "00011230", "name": "FixedShiftRight"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}]
// refs: ["0x00010d60", "0x00010d98", "0x00011158", "0x000111e4", "0x00011230", "0x0001151c", "0x0001155c", "0x00013cdc", "0x0001de6c", "0x001279d0", "0x00127c1c", "0x00127c50", "0x00127dcc", "0x00127e74"]


// FixedVec3 normalize. Same range reduction as Length. If scaled squared length <0x4000: <<12,
// inverse sqrt, >>shift, input<<6 then multiply. Otherwise inverse sqrt, >>shift, multiply original
// input. Bug-for-bug: wrapped positive abs-sum >0x6a000000 is nonterminating.

Vec3 * FixedVec3_Normalize(Vec3 *output,Vec3 *value)

{
  bool bVar1;
  int local_74;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  int iStack_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  uint local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  Vec3 *local_20;
  Vec3 *local_1c;
  
  local_20 = value;
  local_1c = output;
  local_2c = FixedAbs(&value->nX);
  local_30 = FixedAbs(&local_20->nY);
  local_28 = FixedAdd(&local_2c,&local_30);
  local_34 = FixedAbs(&local_20->nZ);
  local_24 = FixedAdd(&local_28,&local_34);
  Fixed_Set(&local_38,0xb50000);
  local_3c = 0;
  while (bVar1 = FixedGreater(&local_24,&local_38), bVar1) {
    local_38 = local_38 << 1;
    local_3c = local_3c + 2;
  }
  local_40 = FixedShiftRight(&local_20->nX,local_3c);
  local_44 = FixedShiftRight(&local_20->nY,local_3c);
  local_48 = FixedShiftRight(&local_20->nZ,local_3c);
  local_54 = FixedMultiply(&local_40,&local_40);
  local_58 = FixedMultiply(&local_44,&local_44);
  local_50 = FixedAdd(&local_54,&local_58);
  local_5c = FixedMultiply(&local_48,&local_48);
  local_4c = FixedAdd(&local_50,&local_5c);
  Fixed_Set(&iStack_60,0x4000);
  bVar1 = FixedLess(&local_4c,&iStack_60);
  if (bVar1) {
    local_4c = local_4c << 0xc;
    local_64 = FixedInverseSqrtDuplicate(&local_4c);
    Fixed_Copy(&local_4c,&local_64);
    local_4c = local_4c >> (local_3c & 0xff);
    local_1c->nX = local_20->nX << 6;
    local_1c->nY = local_20->nY << 6;
    local_1c->nZ = local_20->nZ << 6;
    FixedMultiplyAssign((uint *)local_1c,&local_4c);
    FixedMultiplyAssign((uint *)&local_1c->nY,&local_4c);
    FixedMultiplyAssign((uint *)&local_1c->nZ,&local_4c);
  }
  else {
    local_68 = FixedInverseSqrtDuplicate(&local_4c);
    Fixed_Copy(&local_4c,&local_68);
    local_4c = local_4c >> (local_3c & 0xff);
    local_6c = FixedMultiply(&local_20->nX,&local_4c);
    Fixed_Copy(&local_1c->nX,&local_6c);
    local_70 = FixedMultiply(&local_20->nY,&local_4c);
    Fixed_Copy(&local_1c->nY,&local_70);
    local_74 = FixedMultiply(&local_20->nZ,&local_4c);
    Fixed_Copy(&local_1c->nZ,&local_74);
  }
  return local_1c;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00127e84
// Existing name: FixedVec3_Dot
// Exact native signature: int __stdcall FixedVec3_Dot(Vec3 * left, Vec3 * right)
// Body: 0x00127e84..0x00127ebf
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00111a4c", "name": "Bsp_BuildFaceLightmapInfo"}, {"address": "00104b08", "name": "Bsp_BuildLightmapMapping"}, {"address": "00108170", "name": "Bsp_ClipBrush"}, {"address": "00103d34", "name": "Bsp_LightmapFace"}, {"address": "00105940", "name": "Bsp_SampleLightFace"}, {"address": "00105f5c", "name": "Bsp_TraverseLightmapSplat"}, {"address": "0007fad4", "name": "CameraController_ClipCamera"}, {"address": "0007cc44", "name": "CameraController_StartPath"}, {"address": "0007a1ac", "name": "CameraController_Update"}, {"address": "0007e6c8", "name": "CameraController_UpdateFreeLook"}, {"address": "0007ec08", "name": "CameraController_UpdatePath"}, {"address": "00074300", "name": "Enemy_UpdatePerception"}, {"address": "0012116c", "name": "FixedMat4_LookAt"}, {"address": "0012ad00", "name": "FixedVec3_DotDuplicate"}, {"address": "0012ab14", "name": "FixedVec3_Slide"}, {"address": "0001e784", "name": "Kate_Update"}, {"address": "001214b8", "name": "Matrix4_LookAtNegativeZ"}, {"address": "000e6b78", "name": "PhysicUnit_MoveSlide"}, {"address": "00081298", "name": "PlaneDistanceToPoint"}, {"address": "0012ac38", "name": "Plane_FromPointNormal"}, {"address": "0003524c", "name": "PlayerStateSet_CHurt3_Update"}, {"address": "00035e88", "name": "PlayerStateSet_CPush_Update"}, {"address": "0003315c", "name": "PlayerStateSet_CRun_Update"}, {"address": "00077ab8", "name": "Player_IsFacingPoint"}, {"address": "0003ba0c", "name": "Player_SelectAttackTarget"}, {"address": "00039860", "name": "Player_UpdateMovementInput"}, {"address": "0012c9d8", "name": "PointCloud_FromPlane"}, {"address": "0012cdd0", "name": "PointCloud_FromPlaneDuplicate"}, {"address": "0012d3bc", "name": "PointCloud_GetPlane"}, {"address": "0012d75c", "name": "PointCloud_Optimize"}, {"address": "0012fb18", "name": "PointCloud_Validate"}, {"address": "001241bc", "name": "Ray_DotDirection"}, {"address": "00129ce8", "name": "Segment_Intersect"}]
// callees: []
// refs: []


// FixedVec3 dot. LDM loads all components; SMULL then two SMLAL form one signed 64-bit sum; LSR/ORR
// selects bits 16..47. This differs from SquaredLength.

int FixedVec3_Dot(Vec3 *left,Vec3 *right)

{
  longlong lVar1;
  
  lVar1 = (longlong)right->nZ * (longlong)left->nZ +
          (longlong)right->nY * (longlong)left->nY + (longlong)left->nX * (longlong)right->nX;
  return (uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10;
}


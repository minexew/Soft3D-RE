// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000116c8
// Existing name: FixedNegate
// Exact native signature: undefined4 __stdcall FixedNegate(int * param_1)
// Body: 0x000116c8..0x00011707
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "001127c8", "name": "BillboardGroup_Render"}, {"address": "00104b08", "name": "Bsp_BuildLightmapMapping"}, {"address": "00103d34", "name": "Bsp_LightmapFace"}, {"address": "000ff964", "name": "Bsp_RenderFace"}, {"address": "00105940", "name": "Bsp_SampleLightFace"}, {"address": "000fe714", "name": "Bsp_TestDynamicLightVisibility"}, {"address": "00107db4", "name": "Bsp_TraceBox"}, {"address": "00108a78", "name": "Bsp_TraceNode"}, {"address": "00105f5c", "name": "Bsp_TraverseLightmapSplat"}, {"address": "0007cc44", "name": "CameraController_StartPath"}, {"address": "0007e6c8", "name": "CameraController_UpdateFreeLook"}, {"address": "0007ec08", "name": "CameraController_UpdatePath"}, {"address": "000877ec", "name": "CameraPathCollection_GetBounds"}, {"address": "0012116c", "name": "FixedMat4_LookAt"}, {"address": "00124e78", "name": "FixedSinLookup"}, {"address": "00124fb0", "name": "FixedTan"}, {"address": "0012a1f8", "name": "FixedVec3_AngleXZ"}, {"address": "00013968", "name": "FixedVec3_Negate"}, {"address": "001284fc", "name": "FixedVec3_RotateEuler"}, {"address": "00127000", "name": "FixedVec4_Cross3"}, {"address": "000cf8ec", "name": "Frustum_IsPointOutside"}, {"address": "000377a0", "name": "GunFire_Ctor"}, {"address": "000371c0", "name": "GunFire_CtorDuplicate"}, {"address": "0011be64", "name": "Matrix4_Invert"}, {"address": "001214b8", "name": "Matrix4_LookAtNegativeZ"}, {"address": "0011e99c", "name": "Matrix4_RotateEuler"}, {"address": "00122ea4", "name": "Matrix4_SetFrustum"}, {"address": "00121738", "name": "Matrix4_SetOrtho"}, {"address": "00121cc8", "name": "Matrix4_SetOrthoBounds"}, {"address": "00122930", "name": "Matrix4_SetPerspective"}, {"address": "001223ac", "name": "Matrix4_SetPerspectiveTanPositiveDepth"}, {"address": "00123820", "name": "Matrix4_SetPlaneProjection"}, {"address": "0011f2a8", "name": "Matrix4_SetRotateEuler"}, {"address": "0011dc28", "name": "Matrix4_SetRotateX"}, {"address": "0011e1bc", "name": "Matrix4_SetRotateY"}, {"address": "0011e750", "name": "Matrix4_SetRotateZ"}, {"address": "00123564", "name": "Matrix4_SetViewport"}, {"address": "000454a4", "name": "MyGameUnitMgr_AddEnemy"}, {"address": "000ed6d4", "name": "ObjectMaterial_Update"}, {"address": "0012ac38", "name": "Plane_FromPointNormal"}, {"address": "00039860", "name": "Player_UpdateMovementInput"}, {"address": "0012da7c", "name": "PointCloud_Classify"}, {"address": "0012ef20", "name": "PointCloud_ClipBothAllocBroken"}, {"address": "0012e56c", "name": "PointCloud_ClipPositiveAllocBroken"}, {"address": "0012dbd4", "name": "PointCloud_ClipPositiveInPlace"}, {"address": "0012d3bc", "name": "PointCloud_GetPlane"}, {"address": "0012fb18", "name": "PointCloud_Validate"}, {"address": "0012ade8", "name": "Quaternion_Conjugate"}, {"address": "0012ae8c", "name": "Quaternion_Inverse"}, {"address": "0012bf1c", "name": "Quaternion_Lerp"}]
// callees: [{"address": "00010d98", "name": "Fixed_Set"}]
// refs: ["0x00010d98"]


// Signed 32-bit negation with native modulo-2^32 wrapping; INT32_MIN remains INT32_MIN.

undefined4 FixedNegate(int *param_1)

{
  undefined4 local_18;
  int *local_14;
  
  local_14 = param_1;
  Fixed_Set(&local_18,-*param_1);
  return local_18;
}


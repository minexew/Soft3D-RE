// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00011608
// Existing name: FixedSubtract
// Exact native signature: int __stdcall FixedSubtract(int * left, int * right)
// Body: 0x00011608..0x00011653
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00115f30", "name": "Animation_SampleTransform"}, {"address": "000854e4", "name": "BezierCurve3_Evaluate"}, {"address": "00085738", "name": "BezierCurve3_EvaluateDerivative"}, {"address": "00085994", "name": "BezierCurve3_EvaluateSecondDerivative"}, {"address": "001127c8", "name": "BillboardGroup_Render"}, {"address": "00104b08", "name": "Bsp_BuildLightmapMapping"}, {"address": "00100ba4", "name": "Bsp_ClipEdge"}, {"address": "000fe2cc", "name": "Bsp_GetLightIntensity"}, {"address": "00103d34", "name": "Bsp_LightmapFace"}, {"address": "0010f664", "name": "Bsp_LoadVertexLights"}, {"address": "00100f60", "name": "Bsp_ProjectPolygon"}, {"address": "00105940", "name": "Bsp_SampleLightFace"}, {"address": "00108a78", "name": "Bsp_TraceNode"}, {"address": "001074c0", "name": "Bsp_TraceNodeRecursive"}, {"address": "00105f5c", "name": "Bsp_TraverseLightmapSplat"}, {"address": "0008cdd4", "name": "BullyDay3_TestAttackHit"}, {"address": "00025af0", "name": "BullyDay5_TestAttackHit"}, {"address": "00081f68", "name": "Bully_TestAttackHit"}, {"address": "00129824", "name": "CalculateFixedPointDistance"}, {"address": "0007fad4", "name": "CameraController_ClipCamera"}, {"address": "00079e38", "name": "CameraController_ConfigureOrbit"}, {"address": "00080978", "name": "CameraController_MoveCamera"}, {"address": "0007b608", "name": "CameraController_Reset"}, {"address": "0007c06c", "name": "CameraController_SetOrbitFollowMode"}, {"address": "0007cc44", "name": "CameraController_StartPath"}, {"address": "0007a1ac", "name": "CameraController_Update"}, {"address": "0007dd9c", "name": "CameraController_UpdateOrbitFollow"}, {"address": "0007ec08", "name": "CameraController_UpdatePath"}, {"address": "00086ba0", "name": "CameraPathCollection_EvaluateDerivative"}, {"address": "0008689c", "name": "CameraPathCollection_EvaluatePosition"}, {"address": "00086288", "name": "CameraPathCollection_RebuildTiming"}, {"address": "000e1d2c", "name": "CameraSpot_ComputeRotation"}, {"address": "00125cc4", "name": "Color4_AdjustContrast"}, {"address": "001264c4", "name": "Color4_AdjustContrastRGB"}, {"address": "00125e70", "name": "Color4_AdjustSaturation"}, {"address": "00126658", "name": "Color4_AdjustSaturationRGB"}, {"address": "00126060", "name": "Color4_Lerp"}, {"address": "00126830", "name": "Color4_LerpRGB"}, {"address": "00125bb8", "name": "Color4_Negate"}, {"address": "001263f4", "name": "Color4_NegateRGB"}, {"address": "000210ec", "name": "DarkKen_SelectAttack"}, {"address": "00021504", "name": "DarkKen_TestAttackHit"}, {"address": "00074784", "name": "Enemy_UpdateChase"}, {"address": "00074644", "name": "Enemy_UpdateIdle"}, {"address": "00074300", "name": "Enemy_UpdatePerception"}, {"address": "000925b0", "name": "FatMaid_UpdateChase"}, {"address": "000b3f34", "name": "FixedMat4_ProjectPoint"}, {"address": "000b3834", "name": "FixedMat4_ProjectPointChecked"}, {"address": "00127ec0", "name": "FixedVec3_Cross"}, {"address": "001296f4", "name": "FixedVec3_DistanceSquared"}]
// callees: [{"address": "00010d98", "name": "Fixed_Set"}]
// refs: ["0x00010d98"]


// Signed 32-bit subtraction with native modulo-2^32 wrapping. RSB computes left - right, not right
// - left.

int FixedSubtract(int *left,int *right)

{
  int local_1c;
  int *local_18;
  int *local_14;
  
  local_18 = right;
  local_14 = left;
  Fixed_Set(&local_1c,*left - *right);
  return local_1c;
}


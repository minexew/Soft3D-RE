// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00011158
// Existing name: FixedMultiply
// Exact native signature: int __stdcall FixedMultiply(int * left, int * right)
// Body: 0x00011158..0x000111af
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0004b78c", "name": "AboutDlg_PrepareModelRenderer"}, {"address": "001166b4", "name": "Animation_SampleMorph"}, {"address": "00115f30", "name": "Animation_SampleTransform"}, {"address": "000854e4", "name": "BezierCurve3_Evaluate"}, {"address": "00085738", "name": "BezierCurve3_EvaluateDerivative"}, {"address": "00085994", "name": "BezierCurve3_EvaluateSecondDerivative"}, {"address": "001127c8", "name": "BillboardGroup_Render"}, {"address": "000e3f00", "name": "BlindShader_Render"}, {"address": "00102fdc", "name": "Bsp_BlitSpanTexture"}, {"address": "00104b08", "name": "Bsp_BuildLightmapMapping"}, {"address": "001093b8", "name": "Bsp_ClassifyPointGeneral"}, {"address": "00108170", "name": "Bsp_ClipBrush"}, {"address": "00104364", "name": "Bsp_GenerateLightmapTexture"}, {"address": "0010f664", "name": "Bsp_LoadVertexLights"}, {"address": "0010254c", "name": "Bsp_OpenSpan"}, {"address": "00100f60", "name": "Bsp_ProjectPolygon"}, {"address": "000ff964", "name": "Bsp_RenderFace"}, {"address": "00105940", "name": "Bsp_SampleLightFace"}, {"address": "00108a78", "name": "Bsp_TraceNode"}, {"address": "001074c0", "name": "Bsp_TraceNodeRecursive"}, {"address": "00105f5c", "name": "Bsp_TraverseLightmapSplat"}, {"address": "0008d230", "name": "BullyDay3_ReceivePlayerAttack"}, {"address": "00024838", "name": "BullyDay5_ReceivePlayerAttack"}, {"address": "00129824", "name": "CalculateFixedPointDistance"}, {"address": "00116fec", "name": "CalculateSpatialSoundVolume"}, {"address": "0007fad4", "name": "CameraController_ClipCamera"}, {"address": "00079e38", "name": "CameraController_ConfigureOrbit"}, {"address": "0007b608", "name": "CameraController_Reset"}, {"address": "0007c34c", "name": "CameraController_SetOffsetFollowMode"}, {"address": "0007cc44", "name": "CameraController_StartPath"}, {"address": "0007a1ac", "name": "CameraController_Update"}, {"address": "0007dd9c", "name": "CameraController_UpdateOrbitFollow"}, {"address": "0007ec08", "name": "CameraController_UpdatePath"}, {"address": "000e1d2c", "name": "CameraSpot_ComputeRotation"}, {"address": "000fc8c0", "name": "Camera_Ctor"}, {"address": "000fc238", "name": "Camera_CtorDuplicate"}, {"address": "000fd138", "name": "Camera_SetProjection"}, {"address": "00125cc4", "name": "Color4_AdjustContrast"}, {"address": "001264c4", "name": "Color4_AdjustContrastRGB"}, {"address": "00125e70", "name": "Color4_AdjustSaturation"}, {"address": "00126658", "name": "Color4_AdjustSaturationRGB"}, {"address": "00126060", "name": "Color4_Lerp"}, {"address": "00126830", "name": "Color4_LerpRGB"}, {"address": "00076c94", "name": "Creature_NavigateTo"}, {"address": "00021504", "name": "DarkKen_TestAttackHit"}, {"address": "000752f0", "name": "Enemy_Damage"}, {"address": "000f06e8", "name": "FakeShadow_Initialize"}, {"address": "00092d80", "name": "FatMaid_CanThrowProjectile"}, {"address": "00125050", "name": "FixedArcSine"}, {"address": "0012558c", "name": "FixedArcTangentUnit"}]
// callees: [{"address": "00010d98", "name": "Fixed_Set"}]
// refs: ["0x00010d98"]


// Signed 16.16 multiply. SMULL forms the full signed 64-bit product; LSR low-word 16 and OR
// high-word LSL 16 returns bits 16..47 with 32-bit wrapping.

int FixedMultiply(int *left,int *right)

{
  int local_28;
  uint local_24;
  int *local_20;
  int *local_1c;
  
  local_24 = (uint)((longlong)*left * (longlong)*right) >> 0x10 |
             (int)((ulonglong)((longlong)*left * (longlong)*right) >> 0x20) << 0x10;
  local_20 = right;
  local_1c = left;
  Fixed_Set(&local_28,local_24);
  return local_28;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000111e4
// Existing name: FixedAdd
// Exact native signature: undefined4 __stdcall FixedAdd(int * param_1, int * param_2)
// Body: 0x000111e4..0x0001122f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00115f30", "name": "Animation_SampleTransform"}, {"address": "001127c8", "name": "BillboardGroup_Render"}, {"address": "00102fdc", "name": "Bsp_BlitSpanTexture"}, {"address": "00111a4c", "name": "Bsp_BuildFaceLightmapInfo"}, {"address": "00104b08", "name": "Bsp_BuildLightmapMapping"}, {"address": "00109fe4", "name": "Bsp_ClassifyPoint"}, {"address": "001093b8", "name": "Bsp_ClassifyPointGeneral"}, {"address": "00108170", "name": "Bsp_ClipBrush"}, {"address": "001070c8", "name": "Bsp_FindLeaf"}, {"address": "00103d34", "name": "Bsp_LightmapFace"}, {"address": "0010254c", "name": "Bsp_OpenSpan"}, {"address": "00100f60", "name": "Bsp_ProjectPolygon"}, {"address": "000fee84", "name": "Bsp_RenderVisibleNodes"}, {"address": "00105940", "name": "Bsp_SampleLightFace"}, {"address": "000fe714", "name": "Bsp_TestDynamicLightVisibility"}, {"address": "00108a78", "name": "Bsp_TraceNode"}, {"address": "001074c0", "name": "Bsp_TraceNodeRecursive"}, {"address": "00105f5c", "name": "Bsp_TraverseLightmapSplat"}, {"address": "000ff15c", "name": "Bsp_TraverseVisibleNodes"}, {"address": "00081f68", "name": "Bully_TestAttackHit"}, {"address": "00129824", "name": "CalculateFixedPointDistance"}, {"address": "00079e38", "name": "CameraController_ConfigureOrbit"}, {"address": "0007cc44", "name": "CameraController_StartPath"}, {"address": "0007a1ac", "name": "CameraController_Update"}, {"address": "0007ec08", "name": "CameraController_UpdatePath"}, {"address": "000e1d2c", "name": "CameraSpot_ComputeRotation"}, {"address": "00125cc4", "name": "Color4_AdjustContrast"}, {"address": "001264c4", "name": "Color4_AdjustContrastRGB"}, {"address": "00125e70", "name": "Color4_AdjustSaturation"}, {"address": "00126658", "name": "Color4_AdjustSaturationRGB"}, {"address": "00126060", "name": "Color4_Lerp"}, {"address": "00126830", "name": "Color4_LerpRGB"}, {"address": "00021c24", "name": "DarkKen_ChooseNextRegion"}, {"address": "00021f04", "name": "DarkKen_SetRegionTarget"}, {"address": "00021504", "name": "DarkKen_TestAttackHit"}, {"address": "000b3f34", "name": "FixedMat4_ProjectPoint"}, {"address": "000b3834", "name": "FixedMat4_ProjectPointChecked"}, {"address": "000b3560", "name": "FixedMat4_TransformDuplicate"}, {"address": "00061ca0", "name": "FixedVec2_Dot"}, {"address": "00061bf8", "name": "FixedVec2_Length"}, {"address": "0012968c", "name": "FixedVec2_SquaredLength"}, {"address": "0012959c", "name": "FixedVec2_TransformDirection"}, {"address": "001292a0", "name": "FixedVec2_TransformMatrix"}, {"address": "001293c0", "name": "FixedVec2_TransformPerspective"}, {"address": "00010f6c", "name": "FixedVec3_Add"}, {"address": "00128114", "name": "FixedVec3_AddComponents"}, {"address": "001296f4", "name": "FixedVec3_DistanceSquared"}, {"address": "00129a0c", "name": "FixedVec3_DistanceToRay"}, {"address": "00127a04", "name": "FixedVec3_Length"}, {"address": "00127b90", "name": "FixedVec3_Normalize"}]
// callees: [{"address": "00010d98", "name": "Fixed_Set"}]
// refs: ["0x00010d98"]


// Signed 32-bit addition with native modulo-2^32 wrapping; inputs point to fixed storage.

undefined4 FixedAdd(int *param_1,int *param_2)

{
  undefined4 local_1c;
  int *local_18;
  int *local_14;
  
  local_18 = param_2;
  local_14 = param_1;
  Fixed_Set(&local_1c,*param_1 + *param_2);
  return local_1c;
}


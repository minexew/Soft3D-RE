// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0001deac
// Existing name: FixedDivide
// Exact native signature: int __stdcall FixedDivide(int * numerator, int * denominator)
// Body: 0x0001deac..0x0001dfb7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0004b78c", "name": "AboutDlg_PrepareModelRenderer"}, {"address": "00099fb0", "name": "AspectRatio_Ctor"}, {"address": "00099f1c", "name": "AspectRatio_CtorDuplicate"}, {"address": "0009a044", "name": "AspectRatio_SetDimensions"}, {"address": "00113f78", "name": "AudioManager_StartMusicFade"}, {"address": "00085c00", "name": "BezierCurve3_Refine"}, {"address": "000e3f00", "name": "BlindShader_Render"}, {"address": "00111a4c", "name": "Bsp_BuildFaceLightmapInfo"}, {"address": "00100ba4", "name": "Bsp_ClipEdge"}, {"address": "0007a1ac", "name": "CameraController_Update"}, {"address": "0007ec08", "name": "CameraController_UpdatePath"}, {"address": "00086ba0", "name": "CameraPathCollection_EvaluateDerivative"}, {"address": "0008689c", "name": "CameraPathCollection_EvaluatePosition"}, {"address": "00086288", "name": "CameraPathCollection_RebuildTiming"}, {"address": "000e1d2c", "name": "CameraSpot_ComputeRotation"}, {"address": "000fc8c0", "name": "Camera_Ctor"}, {"address": "000fc238", "name": "Camera_CtorDuplicate"}, {"address": "000fd138", "name": "Camera_SetProjection"}, {"address": "000fcf48", "name": "Camera_UpdateRoll"}, {"address": "00125488", "name": "FixedArcTangent"}, {"address": "000b3f34", "name": "FixedMat4_ProjectPoint"}, {"address": "000b3834", "name": "FixedMat4_ProjectPointChecked"}, {"address": "001293c0", "name": "FixedVec2_TransformPerspective"}, {"address": "00128f50", "name": "FixedVec3_Project"}, {"address": "00128a1c", "name": "FixedVec3_TransformPerspective"}, {"address": "00126d38", "name": "FixedVec4_DivideByW"}, {"address": "0005fda0", "name": "GameUIDlg_ProjectMapPosition"}, {"address": "0005af24", "name": "GameUIDlg_RenderMap"}, {"address": "0001ce80", "name": "Lord_UpdateLeap"}, {"address": "0011be64", "name": "Matrix4_Invert"}, {"address": "0011cc90", "name": "Matrix4_Invert3x3"}, {"address": "00122ea4", "name": "Matrix4_SetFrustum"}, {"address": "00123208", "name": "Matrix4_SetFrustumNegativeDepth"}, {"address": "00121738", "name": "Matrix4_SetOrtho"}, {"address": "00121cc8", "name": "Matrix4_SetOrthoBounds"}, {"address": "00122040", "name": "Matrix4_SetOrthoBoundsNegativeDepth"}, {"address": "00121a08", "name": "Matrix4_SetOrthoNegativeDepth"}, {"address": "00122930", "name": "Matrix4_SetPerspective"}, {"address": "00122bf0", "name": "Matrix4_SetPerspectiveNegativeDepth"}, {"address": "00122674", "name": "Matrix4_SetPerspectiveTanNegativeDepth"}, {"address": "001223ac", "name": "Matrix4_SetPerspectiveTanPositiveDepth"}, {"address": "00129f3c", "name": "Plane_IntersectRay"}, {"address": "0012ef20", "name": "PointCloud_ClipBothAllocBroken"}, {"address": "0012e56c", "name": "PointCloud_ClipPositiveAllocBroken"}, {"address": "0012dbd4", "name": "PointCloud_ClipPositiveInPlace"}, {"address": "0012d648", "name": "PointCloud_GetCenter"}, {"address": "0012b40c", "name": "Quaternion_FromMatrix"}, {"address": "0012c2a4", "name": "Quaternion_ToAxisAngle"}, {"address": "000c93ac", "name": "Raster_ComputeEdgeStep"}, {"address": "000d5f2c", "name": "Renderer_ClipNearEdge"}]
// callees: [{"address": "0009c608", "name": "Fixed64_DivideSignedWithRemainder"}, {"address": "0001dfdc", "name": "Fixed64_SetInt32"}, {"address": "0009cb30", "name": "Fixed64_ShiftLeft"}, {"address": "0001dfb8", "name": "Fixed_IdentityDuplicate"}, {"address": "00010d98", "name": "Fixed_Set"}]
// refs: ["0x00010d98", "0x0001dfb8", "0x0001dfdc", "0x0009c608", "0x0009cb30"]


// Signed 16.16 division preserving native quotient quirks. Inputs point to 32-bit
// numerator/denominator. A zero denominator returns zero. The signed 64-bit divider at 0x0009b908
// suppresses quotient 1 only when both magnitudes have the same highest-set-bit position, and folds
// quotient bits above 31 into the low word with OR before sign wrapping.

int FixedDivide(int *numerator,int *denominator)

{
  int local_48;
  undefined4 local_44;
  uint auStack_40 [2];
  uint auStack_38 [2];
  uint auStack_30 [2];
  uint uStack_28;
  undefined4 local_24;
  int *local_20;
  int *local_1c;
  
  local_20 = denominator;
  local_1c = numerator;
  Fixed64_SetInt32(auStack_38,*numerator);
  Fixed64_ShiftLeft(auStack_30,auStack_38,0x10);
  Fixed64_SetInt32(auStack_40,*local_20);
  Fixed64_DivideSignedWithRemainder(&uStack_28,auStack_30,auStack_40);
  Fixed_IdentityDuplicate(auStack_40);
  Fixed_IdentityDuplicate(auStack_30);
  Fixed_IdentityDuplicate(auStack_38);
  local_44 = local_24;
  Fixed_Set(&local_48,local_24);
  Fixed_IdentityDuplicate(&uStack_28);
  return local_48;
}


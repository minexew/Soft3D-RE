// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0001de6c
// Existing name: FixedLess
// Exact native signature: bool __stdcall FixedLess(int * param_1, int * param_2)
// Body: 0x0001de6c..0x0001deab
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0004bbc8", "name": "AboutDlg_Update"}, {"address": "00102044", "name": "Bsp_AdvanceSpans"}, {"address": "00111a4c", "name": "Bsp_BuildFaceLightmapInfo"}, {"address": "001093b8", "name": "Bsp_ClassifyPointGeneral"}, {"address": "00108170", "name": "Bsp_ClipBrush"}, {"address": "00100ba4", "name": "Bsp_ClipEdge"}, {"address": "00106dd8", "name": "Bsp_FindNearestPathNode"}, {"address": "00103d34", "name": "Bsp_LightmapFace"}, {"address": "0010e630", "name": "Bsp_LoadPlanes"}, {"address": "00100f60", "name": "Bsp_ProjectPolygon"}, {"address": "000fe714", "name": "Bsp_TestDynamicLightVisibility"}, {"address": "00107db4", "name": "Bsp_TraceBox"}, {"address": "00108a78", "name": "Bsp_TraceNode"}, {"address": "001074c0", "name": "Bsp_TraceNodeRecursive"}, {"address": "0007fad4", "name": "CameraController_ClipCamera"}, {"address": "0007cc44", "name": "CameraController_StartPath"}, {"address": "0007a1ac", "name": "CameraController_Update"}, {"address": "0007e6c8", "name": "CameraController_UpdateFreeLook"}, {"address": "0007ec08", "name": "CameraController_UpdatePath"}, {"address": "00086ba0", "name": "CameraPathCollection_EvaluateDerivative"}, {"address": "0008689c", "name": "CameraPathCollection_EvaluatePosition"}, {"address": "000877ec", "name": "CameraPathCollection_GetBounds"}, {"address": "000e1d2c", "name": "CameraSpot_ComputeRotation"}, {"address": "00125914", "name": "Color4_Clamp"}, {"address": "001261f4", "name": "Color4_ClampRGB"}, {"address": "00076aec", "name": "Creature_HearSound"}, {"address": "00076c94", "name": "Creature_NavigateTo"}, {"address": "0003fc04", "name": "DarkKen_CompareRegionDistanceDescending"}, {"address": "0001fcd0", "name": "DarkKen_CompareRegionDistanceFarthestFirst"}, {"address": "000210ec", "name": "DarkKen_SelectAttack"}, {"address": "00020df8", "name": "DarkKen_UpdateIdle"}, {"address": "00072a8c", "name": "Enemy_MoveTo"}, {"address": "00074300", "name": "Enemy_UpdatePerception"}, {"address": "00092d80", "name": "FatMaid_CanThrowProjectile"}, {"address": "00125050", "name": "FixedArcSine"}, {"address": "00125488", "name": "FixedArcTangent"}, {"address": "000b3f34", "name": "FixedMat4_ProjectPoint"}, {"address": "000b3834", "name": "FixedMat4_ProjectPointChecked"}, {"address": "00127b90", "name": "FixedVec3_Normalize"}, {"address": "001300cc", "name": "FixedVec4_NormalizeRobust"}, {"address": "000af658", "name": "FogShader_BuildAttenuationTable"}, {"address": "000cf8ec", "name": "Frustum_IsPointOutside"}, {"address": "0006d600", "name": "GameSI_GetMagicCubeOrientation"}, {"address": "0001e784", "name": "Kate_Update"}, {"address": "00090ce0", "name": "Lamper_UpdatePerception"}, {"address": "0001cc20", "name": "Lord_CanLeap"}, {"address": "0011cc90", "name": "Matrix4_Invert3x3"}, {"address": "000454a4", "name": "MyGameUnitMgr_AddEnemy"}, {"address": "00126a20", "name": "ObjectBounds_Expand"}, {"address": "00129f3c", "name": "Plane_IntersectRay"}]
// callees: []
// refs: []


// Signed fixed less-than comparison using CMP plus MOVGE/MOVLT.

bool FixedLess(int *param_1,int *param_2)

{
  return *param_1 < *param_2;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0001151c
// Existing name: FixedGreater
// Exact native signature: bool __stdcall FixedGreater(int * param_1, int * param_2)
// Body: 0x0001151c..0x0001155b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0004bbc8", "name": "AboutDlg_Update"}, {"address": "0011338c", "name": "AudioManager_ScheduleSoundInstance"}, {"address": "001127c8", "name": "BillboardGroup_Render"}, {"address": "00102044", "name": "Bsp_AdvanceSpans"}, {"address": "00111a4c", "name": "Bsp_BuildFaceLightmapInfo"}, {"address": "00108170", "name": "Bsp_ClipBrush"}, {"address": "001070c8", "name": "Bsp_FindLeaf"}, {"address": "00100f60", "name": "Bsp_ProjectPolygon"}, {"address": "000ff964", "name": "Bsp_RenderFace"}, {"address": "000fe714", "name": "Bsp_TestDynamicLightVisibility"}, {"address": "00107db4", "name": "Bsp_TraceBox"}, {"address": "00108a78", "name": "Bsp_TraceNode"}, {"address": "001074c0", "name": "Bsp_TraceNodeRecursive"}, {"address": "00024b08", "name": "BullyDay5_UpdateChargeAttack"}, {"address": "00129824", "name": "CalculateFixedPointDistance"}, {"address": "0007fad4", "name": "CameraController_ClipCamera"}, {"address": "00080978", "name": "CameraController_MoveCamera"}, {"address": "0007cc44", "name": "CameraController_StartPath"}, {"address": "0007a1ac", "name": "CameraController_Update"}, {"address": "0007e2f0", "name": "CameraController_UpdateFirstPerson"}, {"address": "0007e6c8", "name": "CameraController_UpdateFreeLook"}, {"address": "0007dd9c", "name": "CameraController_UpdateOrbitFollow"}, {"address": "0007ec08", "name": "CameraController_UpdatePath"}, {"address": "00086ba0", "name": "CameraPathCollection_EvaluateDerivative"}, {"address": "0008689c", "name": "CameraPathCollection_EvaluatePosition"}, {"address": "000877ec", "name": "CameraPathCollection_GetBounds"}, {"address": "00086288", "name": "CameraPathCollection_RebuildTiming"}, {"address": "000e1d2c", "name": "CameraSpot_ComputeRotation"}, {"address": "000fcf48", "name": "Camera_UpdateRoll"}, {"address": "00125914", "name": "Color4_Clamp"}, {"address": "001261f4", "name": "Color4_ClampRGB"}, {"address": "0003fc04", "name": "DarkKen_CompareRegionDistanceDescending"}, {"address": "0001fcd0", "name": "DarkKen_CompareRegionDistanceFarthestFirst"}, {"address": "00073400", "name": "Enemy_AdvanceWaypoint"}, {"address": "00074bc8", "name": "Enemy_SelectAttack"}, {"address": "00074644", "name": "Enemy_UpdateIdle"}, {"address": "00092d80", "name": "FatMaid_CanThrowProjectile"}, {"address": "00125050", "name": "FixedArcSine"}, {"address": "00125488", "name": "FixedArcTangent"}, {"address": "0012a1f8", "name": "FixedVec3_AngleXZ"}, {"address": "00127a04", "name": "FixedVec3_Length"}, {"address": "00127b90", "name": "FixedVec3_Normalize"}, {"address": "001300cc", "name": "FixedVec4_NormalizeRobust"}, {"address": "000af658", "name": "FogShader_BuildAttenuationTable"}, {"address": "0006d600", "name": "GameSI_GetMagicCubeOrientation"}, {"address": "0005af24", "name": "GameUIDlg_RenderMap"}, {"address": "000566cc", "name": "GameUIDlg_Update"}, {"address": "000610e0", "name": "GameUI_OpenMap"}, {"address": "0001ea84", "name": "Kate_UpdateIdle"}, {"address": "0001cc20", "name": "Lord_CanLeap"}]
// callees: []
// refs: []


// Signed fixed greater-than comparison using CMP plus MOVLE/MOVGT; this is signed GT, not unsigned
// HI.

bool FixedGreater(int *param_1,int *param_2)

{
  return *param_2 < *param_1;
}


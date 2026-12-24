// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00013ab4
// Existing name: FixedGreaterEqual
// Exact native signature: bool __stdcall FixedGreaterEqual(int * param_1, int * param_2)
// Body: 0x00013ab4..0x00013af3
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00109fe4", "name": "Bsp_ClassifyPoint"}, {"address": "001093b8", "name": "Bsp_ClassifyPointGeneral"}, {"address": "00108170", "name": "Bsp_ClipBrush"}, {"address": "00100ba4", "name": "Bsp_ClipEdge"}, {"address": "0010097c", "name": "Bsp_ClipPolygon"}, {"address": "00106dd8", "name": "Bsp_FindNearestPathNode"}, {"address": "000fe2cc", "name": "Bsp_GetLightIntensity"}, {"address": "0010f664", "name": "Bsp_LoadVertexLights"}, {"address": "0010254c", "name": "Bsp_OpenSpan"}, {"address": "00100f60", "name": "Bsp_ProjectPolygon"}, {"address": "00101e94", "name": "Bsp_SortSpans"}, {"address": "00108a78", "name": "Bsp_TraceNode"}, {"address": "000ff15c", "name": "Bsp_TraverseVisibleNodes"}, {"address": "000244e8", "name": "BullyDay5_UpdateChase"}, {"address": "000240b4", "name": "BullyDay5_UpdateIdle"}, {"address": "00086ba0", "name": "CameraPathCollection_EvaluateDerivative"}, {"address": "0008689c", "name": "CameraPathCollection_EvaluatePosition"}, {"address": "00076c94", "name": "Creature_NavigateTo"}, {"address": "00020df8", "name": "DarkKen_UpdateIdle"}, {"address": "0007388c", "name": "Enemy_Update"}, {"address": "0012a1f8", "name": "FixedVec3_AngleXZ"}, {"address": "000223a0", "name": "ObjectBounds_ContainsPoint"}, {"address": "000139cc", "name": "ObjectBounds_Overlap"}, {"address": "000ed6d4", "name": "ObjectMaterial_Update"}, {"address": "00036f98", "name": "Player_HasHorizontalVelocity"}, {"address": "00077ab8", "name": "Player_IsFacingPoint"}, {"address": "0003ba0c", "name": "Player_SelectAttackTarget"}, {"address": "0012c9d8", "name": "PointCloud_FromPlane"}, {"address": "0012cdd0", "name": "PointCloud_FromPlaneDuplicate"}, {"address": "0012b40c", "name": "Quaternion_FromMatrix"}, {"address": "0012c2a4", "name": "Quaternion_ToAxisAngle"}, {"address": "000c93ac", "name": "Raster_ComputeEdgeStep"}, {"address": "000b446c", "name": "Renderer_RenderSprite"}, {"address": "001364c0", "name": "ScriptValue_EvaluateOperation"}, {"address": "000132d0", "name": "Victor_UpdateChase"}, {"address": "00013050", "name": "Victor_UpdateIdle"}]
// callees: []
// refs: []


// Signed fixed greater-than-or-equal comparison using CMP plus MOVLT/MOVGE.

bool FixedGreaterEqual(int *param_1,int *param_2)

{
  return *param_2 <= *param_1;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00011654
// Existing name: FixedLessEqual
// Exact native signature: bool __stdcall FixedLessEqual(int * param_1, int * param_2)
// Body: 0x00011654..0x00011693
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00083364", "name": "Boss_Update"}, {"address": "00109fe4", "name": "Bsp_ClassifyPoint"}, {"address": "00108170", "name": "Bsp_ClipBrush"}, {"address": "00108a78", "name": "Bsp_TraceNode"}, {"address": "000ff15c", "name": "Bsp_TraverseVisibleNodes"}, {"address": "000244e8", "name": "BullyDay5_UpdateChase"}, {"address": "000240b4", "name": "BullyDay5_UpdateIdle"}, {"address": "0007a1ac", "name": "CameraController_Update"}, {"address": "0007ec08", "name": "CameraController_UpdatePath"}, {"address": "00077a18", "name": "Creature_IsWithinRadius"}, {"address": "00073dd8", "name": "Enemy_BeginChase"}, {"address": "00074784", "name": "Enemy_UpdateChase"}, {"address": "000925b0", "name": "FatMaid_UpdateChase"}, {"address": "0012116c", "name": "FixedMat4_LookAt"}, {"address": "0012a1f8", "name": "FixedVec3_AngleXZ"}, {"address": "00129a0c", "name": "FixedVec3_DistanceToRay"}, {"address": "00066fc8", "name": "GameSI_SetFog"}, {"address": "0008fabc", "name": "Ghost_Update"}, {"address": "0001ce80", "name": "Lord_UpdateLeap"}, {"address": "000223a0", "name": "ObjectBounds_ContainsPoint"}, {"address": "000139cc", "name": "ObjectBounds_Overlap"}, {"address": "000ed6d4", "name": "ObjectMaterial_Update"}, {"address": "000e6b78", "name": "PhysicUnit_MoveSlide"}, {"address": "00129ba4", "name": "Plane_DistanceAndProject"}, {"address": "0003ba0c", "name": "Player_SelectAttackTarget"}, {"address": "00039860", "name": "Player_UpdateMovementInput"}, {"address": "000b446c", "name": "Renderer_RenderSprite"}, {"address": "000cfa90", "name": "Renderer_TestBoundsFrustum"}, {"address": "001364c0", "name": "ScriptValue_EvaluateOperation"}, {"address": "00129ce8", "name": "Segment_Intersect"}, {"address": "000132d0", "name": "Victor_UpdateChase"}, {"address": "00013050", "name": "Victor_UpdateIdle"}, {"address": "000105f0", "name": "Worm_UpdateAlert"}, {"address": "00010864", "name": "Worm_UpdateAttack"}]
// callees: []
// refs: []


// Signed fixed less-than-or-equal comparison using CMP plus MOVGT/MOVLE.

bool FixedLessEqual(int *param_1,int *param_2)

{
  return *param_1 <= *param_2;
}


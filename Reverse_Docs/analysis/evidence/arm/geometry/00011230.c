// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00011230
// Existing name: FixedShiftRight
// Exact native signature: int __stdcall FixedShiftRight(int * value, uint shift)
// Body: 0x00011230..0x00011277
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0008cdd4", "name": "BullyDay3_TestAttackHit"}, {"address": "00025af0", "name": "BullyDay5_TestAttackHit"}, {"address": "00081f68", "name": "Bully_TestAttackHit"}, {"address": "0007cc44", "name": "CameraController_StartPath"}, {"address": "0007ec08", "name": "CameraController_UpdatePath"}, {"address": "00021c24", "name": "DarkKen_ChooseNextRegion"}, {"address": "000210ec", "name": "DarkKen_SelectAttack"}, {"address": "00021f04", "name": "DarkKen_SetRegionTarget"}, {"address": "00021504", "name": "DarkKen_TestAttackHit"}, {"address": "00074300", "name": "Enemy_UpdatePerception"}, {"address": "000b3f34", "name": "FixedMat4_ProjectPoint"}, {"address": "000b3834", "name": "FixedMat4_ProjectPointChecked"}, {"address": "00127a04", "name": "FixedVec3_Length"}, {"address": "00127b90", "name": "FixedVec3_Normalize"}, {"address": "001300cc", "name": "FixedVec4_NormalizeRobust"}, {"address": "0001e784", "name": "Kate_Update"}, {"address": "00090b5c", "name": "Lamper_TestAttackHit"}, {"address": "0001c18c", "name": "Lord_TestAttackHit"}, {"address": "0001ce80", "name": "Lord_UpdateLeap"}, {"address": "00126b6c", "name": "ObjectBounds_Center"}, {"address": "000ee0a8", "name": "ObjectGroup_UpdateLod"}, {"address": "000ebfc8", "name": "Object_GetCameraDepth"}, {"address": "000e964c", "name": "Object_Load"}, {"address": "000d5f2c", "name": "Renderer_ClipNearEdge"}, {"address": "000b3bb4", "name": "Renderer_ProjectPoint"}, {"address": "000b446c", "name": "Renderer_RenderSprite"}, {"address": "0002ca50", "name": "Scene_BeginMapLoad"}, {"address": "000134ec", "name": "Victor_TestAttackHit"}, {"address": "000102d8", "name": "Worm_Update"}]
// callees: [{"address": "00010d98", "name": "Fixed_Set"}]
// refs: ["0x00010d98"]


// Signed 32-bit arithmetic right shift with ARM register-count semantics. The count is masked to
// eight bits; counts 32..255 replicate the sign bit and 256 wraps to zero count.

int FixedShiftRight(int *value,uint shift)

{
  int local_1c;
  uint local_18;
  int *local_14;
  
                    // MOV R3,R2,ASR R3: low eight count bits; ASR by 32..255 yields 0 or -1
                    // according to the input sign.
  local_18 = shift;
  local_14 = value;
  Fixed_Set(&local_1c,*value >> (shift & 0xff));
  return local_1c;
}


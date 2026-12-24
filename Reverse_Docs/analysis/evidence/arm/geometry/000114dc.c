// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000114dc
// Existing name: FixedEqual
// Exact native signature: bool __stdcall FixedEqual(int * param_1, int * param_2)
// Body: 0x000114dc..0x0001151b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00108944", "name": "Bsp_ClipLeaf"}, {"address": "0007cc44", "name": "CameraController_StartPath"}, {"address": "0007ec08", "name": "CameraController_UpdatePath"}, {"address": "00011454", "name": "FixedVec3_Equal"}, {"address": "000454a4", "name": "MyGameUnitMgr_AddEnemy"}, {"address": "000e6b78", "name": "PhysicUnit_MoveSlide"}, {"address": "0012ef20", "name": "PointCloud_ClipBothAllocBroken"}, {"address": "0012e56c", "name": "PointCloud_ClipPositiveAllocBroken"}, {"address": "0012dbd4", "name": "PointCloud_ClipPositiveInPlace"}, {"address": "001364c0", "name": "ScriptValue_EvaluateOperation"}]
// callees: []
// refs: []


// Signed fixed equality comparison. The result is one only when the two 32-bit values match.

bool FixedEqual(int *param_1,int *param_2)

{
  return *param_1 == *param_2;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00127ec0
// Existing name: FixedVec3_Cross
// Exact native signature: Vec3 * __stdcall FixedVec3_Cross(Vec3 * output, Vec3 * left, Vec3 * right)
// Body: 0x00127ec0..0x00127ffb
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0007c5c0", "name": "CameraController_SetFirstPersonMode"}, {"address": "0007a1ac", "name": "CameraController_Update"}, {"address": "0007e2f0", "name": "CameraController_UpdateFirstPerson"}, {"address": "0007e6c8", "name": "CameraController_UpdateFreeLook"}, {"address": "0012116c", "name": "FixedMat4_LookAt"}, {"address": "001214b8", "name": "Matrix4_LookAtNegativeZ"}, {"address": "00039860", "name": "Player_UpdateMovementInput"}, {"address": "0012c9d8", "name": "PointCloud_FromPlane"}, {"address": "0012cdd0", "name": "PointCloud_FromPlaneDuplicate"}, {"address": "0012d470", "name": "PointCloud_GetArea"}, {"address": "0012d3bc", "name": "PointCloud_GetPlane"}, {"address": "0012fb18", "name": "PointCloud_Validate"}, {"address": "00129ce8", "name": "Segment_Intersect"}, {"address": "0012a564", "name": "Segment_IntersectsBounds"}, {"address": "000d98c0", "name": "VisUnit_SetDirection"}]
// callees: [{"address": "00011158", "name": "FixedMultiply"}, {"address": "00011608", "name": "FixedSubtract"}, {"address": "00010d60", "name": "Fixed_Copy"}]
// refs: ["0x00010d60", "0x00011158", "0x00011608"]


// FixedVec3 cross. Native minors are y*z-z*y, z*x-x*z, x*y-y*x with separate fixed multiplies and
// wrapped subtraction.

Vec3 * FixedVec3_Cross(Vec3 *output,Vec3 *left,Vec3 *right)

{
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  Vec3 *local_24;
  Vec3 *local_20;
  Vec3 *local_1c;
  
  local_24 = right;
  local_20 = left;
  local_1c = output;
  local_2c = FixedMultiply(&left->nY,&right->nZ);
  local_30 = FixedMultiply(&local_20->nZ,&local_24->nY);
  local_28 = FixedSubtract(&local_2c,&local_30);
  local_38 = FixedMultiply(&local_20->nZ,&local_24->nX);
  local_3c = FixedMultiply(&local_20->nX,&local_24->nZ);
  local_34 = FixedSubtract(&local_38,&local_3c);
  local_44 = FixedMultiply(&local_20->nX,&local_24->nY);
  local_48 = FixedMultiply(&local_20->nY,&local_24->nX);
  local_40 = FixedSubtract(&local_44,&local_48);
  Fixed_Copy(&local_1c->nX,&local_28);
  Fixed_Copy(&local_1c->nY,&local_34);
  Fixed_Copy(&local_1c->nZ,&local_40);
  return local_1c;
}


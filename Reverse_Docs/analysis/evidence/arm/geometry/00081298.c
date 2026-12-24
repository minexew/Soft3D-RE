// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00081298
// Existing name: PlaneDistanceToPoint
// Exact native signature: int __stdcall PlaneDistanceToPoint(Plane * plane, Vec3 * point)
// Body: 0x00081298..0x000812e7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "001070c8", "name": "Bsp_FindLeaf"}, {"address": "00103d34", "name": "Bsp_LightmapFace"}, {"address": "000ff964", "name": "Bsp_RenderFace"}, {"address": "000fee84", "name": "Bsp_RenderVisibleNodes"}, {"address": "00105940", "name": "Bsp_SampleLightFace"}, {"address": "000fe714", "name": "Bsp_TestDynamicLightVisibility"}, {"address": "00108a78", "name": "Bsp_TraceNode"}, {"address": "001074c0", "name": "Bsp_TraceNodeRecursive"}, {"address": "00105f5c", "name": "Bsp_TraverseLightmapSplat"}, {"address": "000ff15c", "name": "Bsp_TraverseVisibleNodes"}, {"address": "0007fad4", "name": "CameraController_ClipCamera"}, {"address": "000cf8ec", "name": "Frustum_IsPointOutside"}, {"address": "00129ba4", "name": "Plane_DistanceAndProject"}, {"address": "00129f3c", "name": "Plane_IntersectRay"}, {"address": "0012da7c", "name": "PointCloud_Classify"}, {"address": "0012ef20", "name": "PointCloud_ClipBothAllocBroken"}, {"address": "0012e56c", "name": "PointCloud_ClipPositiveAllocBroken"}, {"address": "0012dbd4", "name": "PointCloud_ClipPositiveInPlace"}, {"address": "0012fb18", "name": "PointCloud_Validate"}, {"address": "000cff48", "name": "Renderer_PlaneDistanceToPoint"}]
// callees: [{"address": "000111e4", "name": "FixedAdd"}, {"address": "00127e84", "name": "FixedVec3_Dot"}]
// refs: ["0x000111e4", "0x00127e84"]


// Plane distance. Dot(normal,point) with 64-bit Vec3 dot accumulation, then wrapped addition of
// plane distance.

int PlaneDistanceToPoint(Plane *plane,Vec3 *point)

{
  int iVar1;
  int local_20 [2];
  Vec3 *local_18;
  Plane *local_14;
  
  local_18 = point;
  local_14 = plane;
  local_20[0] = FixedVec3_Dot(&plane->vNormal,point);
  iVar1 = FixedAdd(local_20,&local_14->nDistance);
  return iVar1;
}


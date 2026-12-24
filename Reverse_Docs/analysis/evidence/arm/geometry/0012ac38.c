// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0012ac38
// Existing name: Plane_FromPointNormal
// Exact native signature: Plane * __stdcall Plane_FromPointNormal(Plane * output, Vec3 * point, Vec3 * normal)
// Body: 0x0012ac38..0x0012acb3
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00129ce8", "name": "Segment_Intersect"}]
// callees: [{"address": "000116c8", "name": "FixedNegate"}, {"address": "00010f08", "name": "FixedVec3_Copy"}, {"address": "00127e84", "name": "FixedVec3_Dot"}, {"address": "00013860", "name": "FixedVec3_Zero"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00011348", "name": "Fixed_Zero"}]
// refs: ["0x00010d60", "0x00010f08", "0x00011348", "0x000116c8", "0x00013860", "0x00127e84"]


// Plane from point/normal. Copies normal and stores -dot(point,normal).

Plane * Plane_FromPointNormal(Plane *output,Vec3 *point,Vec3 *normal)

{
  int local_24;
  undefined4 local_20;
  Vec3 *local_1c;
  Vec3 *local_18;
  Plane *local_14;
  
  local_1c = normal;
  local_18 = point;
  local_14 = output;
  FixedVec3_Zero((undefined4 *)output);
  Fixed_Zero(&local_14->nDistance);
  FixedVec3_Copy((undefined4 *)local_14,&local_1c->nX);
  local_24 = FixedVec3_Dot(local_18,&local_14->vNormal);
  local_20 = FixedNegate(&local_24);
  Fixed_Copy(&local_14->nDistance,&local_20);
  return local_14;
}


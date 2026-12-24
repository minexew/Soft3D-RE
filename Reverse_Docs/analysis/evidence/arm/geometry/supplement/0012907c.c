// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0012907c
// Existing name: FixedVec3_Unproject
// Exact native signature: Vec3 * __stdcall FixedVec3_Unproject(Vec3 * output, Vec3 * input, Matrix4 * world, Matrix4 * view, Matrix4 * projection, Matrix4 * viewport)
// Body: 0x0012907c..0x0012912b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 230, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:230", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "00128944", "name": "FixedVec3_TransformMatrix"}, {"address": "001291c8", "name": "Matrix4_InvertInto"}]
// refs: ["0x00128944", "0x001291c8"]


// Unproject Vec3. Apply inverse viewport, projection, view, world transforms in that order using
// affine Vec3 transforms; no final homogeneous divide.

Vec3 * FixedVec3_Unproject(Vec3 *output,Vec3 *input,Matrix4 *world,Matrix4 *view,Matrix4 *projection
                          ,Matrix4 *viewport)

{
  Matrix4 MStack_60;
  Matrix4 *local_20;
  Matrix4 *local_1c;
  Vec3 *local_18;
  Vec3 *local_14;
  
  local_20 = view;
  local_1c = world;
  local_18 = input;
  local_14 = output;
  Matrix4_InvertInto(&MStack_60,viewport);
  FixedVec3_TransformMatrix(local_14,local_18,&MStack_60);
  Matrix4_InvertInto(&MStack_60,projection);
  FixedVec3_TransformMatrix(local_14,local_14,&MStack_60);
  Matrix4_InvertInto(&MStack_60,local_20);
  FixedVec3_TransformMatrix(local_14,local_14,&MStack_60);
  Matrix4_InvertInto(&MStack_60,local_1c);
  FixedVec3_TransformMatrix(local_14,local_14,&MStack_60);
  return local_14;
}


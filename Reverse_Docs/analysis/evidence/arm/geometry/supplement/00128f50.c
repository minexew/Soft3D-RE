// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00128f50
// Existing name: FixedVec3_Project
// Exact native signature: Vec3 * __stdcall FixedVec3_Project(Vec3 * output, Vec3 * input, Matrix4 * world, Matrix4 * view, Matrix4 * projection, Matrix4 * viewport)
// Body: 0x00128f50..0x0012907b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 230, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:230", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "0001deac", "name": "FixedDivide"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "00128944", "name": "FixedVec3_TransformMatrix"}, {"address": "00127678", "name": "FixedVec4_TransformMatrix"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "000e7980", "name": "Vec4_FromVec3"}]
// refs: ["0x00008000", "0x00010000", "0x00010d60", "0x00010d98", "0x00011158", "0x0001deac", "0x000e7980", "0x00127678", "0x00128944"]


// Project Vec3. Vec4_FromVec3 supplies initial w=0; apply world, view, projection in order, divide
// xyz by computed w, then affine viewport transform. Identity matrices therefore return zero
// through FixedDivide(1,0).

Vec3 * FixedVec3_Project(Vec3 *output,Vec3 *input,Matrix4 *world,Matrix4 *view,Matrix4 *projection,
                        Matrix4 *viewport)

{
  int local_44;
  int local_40;
  int local_3c;
  int iStack_38;
  int local_34;
  Vec4 VStack_30;
  Matrix4 *local_20;
  Matrix4 *local_1c;
  Vec3 *local_18;
  Vec3 *local_14;
  
  local_20 = view;
  local_1c = world;
  local_18 = input;
  local_14 = output;
  Vec4_FromVec3(&VStack_30.nX,&input->nX);
  FixedVec4_TransformMatrix(&VStack_30,&VStack_30,local_1c);
  FixedVec4_TransformMatrix(&VStack_30,&VStack_30,local_20);
  FixedVec4_TransformMatrix(&VStack_30,&VStack_30,projection);
  Fixed_Set(&iStack_38,0x10000);
  local_34 = FixedDivide(&iStack_38,&VStack_30.nW);
  local_3c = FixedMultiply(&VStack_30.nX,&local_34);
  Fixed_Copy(&local_14->nX,&local_3c);
  local_40 = FixedMultiply(&VStack_30.nY,&local_34);
  Fixed_Copy(&local_14->nY,&local_40);
  local_44 = FixedMultiply(&VStack_30.nZ,&local_34);
  Fixed_Copy(&local_14->nZ,&local_44);
  FixedVec3_TransformMatrix(local_14,local_14,viewport);
  return local_14;
}


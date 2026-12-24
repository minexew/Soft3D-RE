// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00128944
// Existing name: FixedVec3_TransformMatrix
// Exact native signature: void __stdcall FixedVec3_TransformMatrix(Vec3 * output, Vec3 * input, Matrix4 * matrix)
// Body: 0x00128944..0x00128a1b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00087aec", "name": "CameraPathCollection_Transform"}, {"address": "00128f50", "name": "FixedVec3_Project"}, {"address": "0012907c", "name": "FixedVec3_Unproject"}, {"address": "000ee190", "name": "ObjectGroup_UpdateTransforms"}, {"address": "00028ef0", "name": "Object_SampleTransformedMorph"}, {"address": "000ea96c", "name": "Object_UpdateTransform"}, {"address": "00124164", "name": "Ray_Transform"}]
// callees: []
// refs: []


// Affine Vec3 matrix transform. Native output,input,matrix order; rows (0,4,8)+12, (1,5,9)+13,
// (2,6,10)+14 use native 64-bit dot accumulation.

void FixedVec3_TransformMatrix(Vec3 *output,Vec3 *input,Matrix4 *matrix)

{
  longlong lVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = input->nX;
  iVar3 = input->nY;
  iVar4 = input->nZ;
  lVar1 = (longlong)iVar4 * (longlong)matrix->aValues[8] +
          (longlong)iVar3 * (longlong)matrix->aValues[4] +
          (longlong)matrix->aValues[0] * (longlong)iVar2;
  output->nX = ((uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10) +
               matrix->aValues[0xc];
  lVar1 = (longlong)iVar4 * (longlong)matrix->aValues[9] +
          (longlong)iVar3 * (longlong)matrix->aValues[5] +
          (longlong)matrix->aValues[1] * (longlong)iVar2;
  output->nY = ((uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10) +
               matrix->aValues[0xd];
  lVar1 = (longlong)iVar4 * (longlong)matrix->aValues[10] +
          (longlong)iVar3 * (longlong)matrix->aValues[6] +
          (longlong)matrix->aValues[2] * (longlong)iVar2;
  output->nZ = ((uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10) +
               matrix->aValues[0xe];
  return;
}


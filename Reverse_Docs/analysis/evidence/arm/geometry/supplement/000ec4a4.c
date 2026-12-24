// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000ec4a4
// Existing name: Matrix4_BuildFromAxes
// Exact native signature: Matrix4 * __stdcall Matrix4_BuildFromAxes(Matrix4 * output, Vec3 * x, Vec3 * y, Vec3 * z)
// Body: 0x000ec4a4..0x000ec68b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 230, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:230", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000ee190", "name": "ObjectGroup_UpdateTransforms"}, {"address": "000ea96c", "name": "Object_UpdateTransform"}]
// callees: [{"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}]
// refs: ["0x00008000", "0x00010000", "0x00010d60", "0x00010d98"]


// Matrix4 from three axes. Interleaves x/y/z axis components into native storage order without
// normalization.

Matrix4 * Matrix4_BuildFromAxes(Matrix4 *output,Vec3 *x,Vec3 *y,Vec3 *z)

{
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  Vec3 *local_20;
  Vec3 *local_1c;
  Vec3 *local_18;
  Matrix4 *local_14;
  
  local_20 = z;
  local_1c = y;
  local_18 = x;
  local_14 = output;
  Fixed_Copy(output->aValues,&x->nX);
  Fixed_Copy(local_14->aValues + 4,&local_18->nY);
  Fixed_Copy(local_14->aValues + 8,&local_18->nZ);
  Fixed_Copy(local_14->aValues + 1,&local_1c->nX);
  Fixed_Copy(local_14->aValues + 5,&local_1c->nY);
  Fixed_Copy(local_14->aValues + 9,&local_1c->nZ);
  Fixed_Copy(local_14->aValues + 2,&local_20->nX);
  Fixed_Copy(local_14->aValues + 6,&local_20->nY);
  Fixed_Copy(local_14->aValues + 10,&local_20->nZ);
  Fixed_Set(&uStack_24,0);
  Fixed_Copy(local_14->aValues + 3,&uStack_24);
  Fixed_Set(&uStack_28,0);
  Fixed_Copy(local_14->aValues + 7,&uStack_28);
  Fixed_Set(&uStack_2c,0);
  Fixed_Copy(local_14->aValues + 0xb,&uStack_2c);
  Fixed_Set(&uStack_30,0);
  Fixed_Copy(local_14->aValues + 0xc,&uStack_30);
  Fixed_Set(&uStack_34,0);
  Fixed_Copy(local_14->aValues + 0xd,&uStack_34);
  Fixed_Set(&uStack_38,0);
  Fixed_Copy(local_14->aValues + 0xe,&uStack_38);
  Fixed_Set(&uStack_3c,0x10000);
  Fixed_Copy(local_14->aValues + 0xf,&uStack_3c);
  return local_14;
}


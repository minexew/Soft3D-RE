// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0011b874
// Existing name: Matrix4_Transpose
// Exact native signature: Matrix4 * __stdcall Matrix4_Transpose(Matrix4 * output, Matrix4 * input)
// Body: 0x0011b874..0x0011bbab
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000ee190", "name": "ObjectGroup_UpdateTransforms"}, {"address": "000ea96c", "name": "Object_UpdateTransform"}]
// callees: [{"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00011348", "name": "Fixed_Zero"}]
// refs: ["0x00010d60", "0x00011348", "0x0011ba28", "0x0011bb9c"]


// Full Matrix4 transpose. Separate and in-place calls produce indices
// [0,4,8,12,1,5,9,13,2,6,10,14,3,7,11,15]. Distinct from the 3x3 routine at 0x0011bbac.

Matrix4 * Matrix4_Transpose(Matrix4 *output,Matrix4 *input)

{
  undefined4 uStack_1c;
  Matrix4 *local_18;
  Matrix4 *local_14;
  
  local_18 = input;
  local_14 = output;
  if (output == input) {
    Fixed_Zero(&uStack_1c);
    Fixed_Copy(&uStack_1c,local_14->aValues + 1);
    Fixed_Copy(local_14->aValues + 1,local_14->aValues + 4);
    Fixed_Copy(local_14->aValues + 4,&uStack_1c);
    Fixed_Copy(&uStack_1c,local_14->aValues + 2);
    Fixed_Copy(local_14->aValues + 2,local_14->aValues + 8);
    Fixed_Copy(local_14->aValues + 8,&uStack_1c);
    Fixed_Copy(&uStack_1c,local_14->aValues + 3);
    Fixed_Copy(local_14->aValues + 3,local_14->aValues + 0xc);
    Fixed_Copy(local_14->aValues + 0xc,&uStack_1c);
    Fixed_Copy(&uStack_1c,local_14->aValues + 6);
    Fixed_Copy(local_14->aValues + 6,local_14->aValues + 9);
    Fixed_Copy(local_14->aValues + 9,&uStack_1c);
    Fixed_Copy(&uStack_1c,local_14->aValues + 7);
    Fixed_Copy(local_14->aValues + 7,local_14->aValues + 0xd);
    Fixed_Copy(local_14->aValues + 0xd,&uStack_1c);
    Fixed_Copy(&uStack_1c,local_14->aValues + 0xb);
    Fixed_Copy(local_14->aValues + 0xb,local_14->aValues + 0xe);
    Fixed_Copy(local_14->aValues + 0xe,&uStack_1c);
  }
  else {
    Fixed_Copy(output->aValues,input->aValues);
    Fixed_Copy(local_14->aValues + 1,local_18->aValues + 4);
    Fixed_Copy(local_14->aValues + 2,local_18->aValues + 8);
    Fixed_Copy(local_14->aValues + 3,local_18->aValues + 0xc);
    Fixed_Copy(local_14->aValues + 4,local_18->aValues + 1);
    Fixed_Copy(local_14->aValues + 5,local_18->aValues + 5);
    Fixed_Copy(local_14->aValues + 6,local_18->aValues + 9);
    Fixed_Copy(local_14->aValues + 7,local_18->aValues + 0xd);
    Fixed_Copy(local_14->aValues + 8,local_18->aValues + 2);
    Fixed_Copy(local_14->aValues + 9,local_18->aValues + 6);
    Fixed_Copy(local_14->aValues + 10,local_18->aValues + 10);
    Fixed_Copy(local_14->aValues + 0xb,local_18->aValues + 0xe);
    Fixed_Copy(local_14->aValues + 0xc,local_18->aValues + 3);
    Fixed_Copy(local_14->aValues + 0xd,local_18->aValues + 7);
    Fixed_Copy(local_14->aValues + 0xe,local_18->aValues + 0xb);
    Fixed_Copy(local_14->aValues + 0xf,local_18->aValues + 0xf);
  }
  return local_14;
}


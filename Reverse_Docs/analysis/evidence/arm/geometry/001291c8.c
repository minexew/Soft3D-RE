// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x001291c8
// Existing name: Matrix4_InvertInto
// Exact native signature: Matrix4 * __stdcall Matrix4_InvertInto(Matrix4 * output, Matrix4 * input)
// Body: 0x001291c8..0x001291ff
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0012907c", "name": "FixedVec3_Unproject"}]
// callees: [{"address": "0011be64", "name": "Matrix4_Invert"}, {"address": "00050ec8", "name": "Matrix4_Zero"}]
// refs: ["0x00050ec8", "0x0011be64"]


// Inverse wrapper. Zero-initializes output before calling full Matrix4_Invert.

Matrix4 * Matrix4_InvertInto(Matrix4 *output,Matrix4 *input)

{
  Matrix4_Zero(output->aValues);
  Matrix4_Invert(output,input);
  return output;
}


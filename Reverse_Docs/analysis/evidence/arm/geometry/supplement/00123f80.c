// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00123f80
// Existing name: Matrix4_SetValues
// Exact native signature: undefined4 * __stdcall Matrix4_SetValues(undefined4 * param_1, undefined4 param_2, undefined4 param_3, undefined4 param_4, undefined4 param_5, undefined4 param_6, undefined4 param_7, undefined4 param_8, undefined4 param_9, undefined4 param_10, undefined4 param_11, undefined4 param_12, undefined4 param_13, undefined4 param_14, undefined4 param_15, undefined4 param_16, undefined4 param_17)
// Body: 0x00123f80..0x001240e7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 230, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:230", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0011ac98", "name": "Matrix4_Multiply"}]
// callees: []
// refs: []


// Matrix4 SetValues. Stores 16 scalar arguments in increasing native index order; r0 output, first
// three values r1-r3, remaining thirteen on stack.

undefined4 *
Matrix4_SetValues(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8,
                 undefined4 param_9,undefined4 param_10,undefined4 param_11,undefined4 param_12,
                 undefined4 param_13,undefined4 param_14,undefined4 param_15,undefined4 param_16,
                 undefined4 param_17)

{
  *param_1 = param_2;
  param_1[1] = param_3;
  param_1[2] = param_4;
  param_1[3] = param_5;
  param_1[4] = param_6;
  param_1[5] = param_7;
  param_1[6] = param_8;
  param_1[7] = param_9;
  param_1[8] = param_10;
  param_1[9] = param_11;
  param_1[10] = param_12;
  param_1[0xb] = param_13;
  param_1[0xc] = param_14;
  param_1[0xd] = param_15;
  param_1[0xe] = param_16;
  param_1[0xf] = param_17;
  return param_1;
}


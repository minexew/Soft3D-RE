// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000d4568
// Existing name: ScreenBlitter_Ctor
// Exact native signature: undefined4 * __stdcall ScreenBlitter_Ctor(undefined4 * param_1, undefined4 * param_2)
// Body: 0x000d4568..0x000d488f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000f1584", "name": "S3dEngine_ctor"}]
// callees: [{"address": "00031020", "name": "Color565_Ctor"}, {"address": "00011348", "name": "Fixed_Zero"}, {"address": "00031e98", "name": "ScreenDescriptor_GetHeight"}, {"address": "00031ec0", "name": "ScreenDescriptor_GetWidth"}]
// refs: ["0x00000000<0x001539ec<0x001539f0<0x001539f4<0x001539f8<0x001539fc<0x00153a00<0x00153a2c<0x00153a38<0x0015b9dc<0x0015b9e4<0x0015b9ec<0x0015b9f4<0x0015b9fc<0x0015ba04<0x0015ba0c<0x0015ba14<0x0015ba1c<0x0015ba24<0x0015ba2c<0x0015ba34<0x0015ba3c<0x0015ba44<0x0015ba4c<0x0015ba54<0x0015ba5c<0x0015ba64<0x0015ba6c<0x0015ba74<0x0015ba7c<0x0015ba84<0x0015ba8c<0x0015ba94<0x0015ba9c<0x0015baa4", "0x0000001c<0x001539e0<0x001539e8", "0x0000002c<0x00153a0c", "0x00011348", "0x00031020", "0x00031e98", "0x00031ec0", "0x000cff90<0x0015b9d8", "0x000d0138<0x0015b9e0", "0x000d0314<0x0015b9e8", "0x000d04f0<0x0015b9f0", "0x000d06cc<0x0015b9f8", "0x000d08a8<0x0015ba00", "0x000d0a84<0x0015ba08", "0x000d0c54<0x0015ba10", "0x000d0e58<0x0015ba18", "0x000d105c<0x0015ba20", "0x000d1260<0x0015ba28", "0x000d1464<0x0015ba30", "0x000d1668<0x0015ba38", "0x000d1890<0x0015ba40", "0x000d1aec<0x0015ba48", "0x000d1d48<0x0015ba50", "0x000d1fa4<0x0015ba58", "0x000d2200<0x0015ba60", "0x000d245c<0x0015ba68", "0x000d2698<0x0015ba70", "0x000d2908<0x0015ba78", "0x000d2b78<0x0015ba80", "0x000d2de8<0x0015ba88", "0x000d3058<0x0015ba90", "0x000d32c8<0x0015ba98", "0x000d3500<0x0015baa0", "0x000d4890", "0x000d4894", "0x000d4898", "0x000d489c", "0x000d48a0", "0x000d48a4", "0x000d48a8", "0x000d48ac", "0x000d48b0", "0x000d48b4", "0x000d48b8", "0x000d48bc", "0x000d48c0", "0x000d48c4", "0x000d48c8", "0x000d48cc", "0x000d48d0", "0x000d48d4", "0x000d48d8", "0x000d48dc", "0x000d48e0", "0x000d48e4", "0x000d48e8", "0x000d48ec", "0x000d48f0", "0x000d48f4", "0x001539d8", "0x001539dc", "0x001539e0", "0x001539e4", "0x001539e8", "0x001539ec", "0x001539f0", "0x001539f4", "0x001539f8", "0x001539fc", "0x00153a00", "0x00153a04", "0x00153a08", "0x00153a0c", "0x00153a10", "0x00153a14", "0x00153a18", "0x00153a1c", "0x00153a20", "0x00153a24", "0x00153a28", "0x00153a2c", "0x00153a30", "0x00153a34", "0x00153a38", "0x00153a3c", "0x00153a40", "0x00153a44", "0x00153a48", "0x00153a4c", "0x00153a50", "0x00153a54", "0x00153a58", "0x00153a5c", "0x00153a60", "0x00153a64", "0x00153a68", "0x00153a6c", "0x00153a70", "0x00153a74", "0x00153a78", "0x00153a7c", "0x00153a80", "0x00153a84", "0x00153a88", "0x00153a8c", "0x00153a90", "0x00153a94", "0x00153a98", "0x00153a9c", "0x00153aa0", "0x00153aa4", "0x0015b9d8<0x000d4890", "0x0015b9dc", "0x0015b9e0<0x000d4894", "0x0015b9e4", "0x0015b9e8<0x000d4898", "0x0015b9ec", "0x0015b9f0<0x000d489c", "0x0015b9f4", "0x0015b9f8<0x000d48a0", "0x0015b9fc", "0x0015ba00<0x000d48a4", "0x0015ba04", "0x0015ba08<0x000d48a8", "0x0015ba0c", "0x0015ba10<0x000d48ac", "0x0015ba14", "0x0015ba18<0x000d48b0", "0x0015ba1c", "0x0015ba20<0x000d48b4", "0x0015ba24", "0x0015ba28<0x000d48b8", "0x0015ba2c", "0x0015ba30<0x000d48bc", "0x0015ba34", "0x0015ba38<0x000d48c0", "0x0015ba3c", "0x0015ba40<0x000d48c4", "0x0015ba44", "0x0015ba48<0x000d48c8", "0x0015ba4c", "0x0015ba50<0x000d48cc", "0x0015ba54", "0x0015ba58<0x000d48d0", "0x0015ba5c", "0x0015ba60<0x000d48d4", "0x0015ba64", "0x0015ba68<0x000d48d8", "0x0015ba6c", "0x0015ba70<0x000d48dc", "0x0015ba74", "0x0015ba78<0x000d48e0", "0x0015ba7c", "0x0015ba80<0x000d48e4", "0x0015ba84", "0x0015ba88<0x000d48e8", "0x0015ba8c", "0x0015ba90<0x000d48ec", "0x0015ba94", "0x0015ba98<0x000d48f0", "0x0015ba9c", "0x0015baa0<0x000d48f4", "0x0015baa4", "0xffffffec<0x00153a88", "0xffffffef<0x00153a7c", "0xfffffff2<0x00153a70", "0xfffffff7<0x00153a5c", "0xfffffffa<0x00153a50"]


undefined4 * ScreenBlitter_Ctor(undefined4 *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  
  param_1[2] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  *(undefined1 *)(param_1 + 6) = 0;
  param_1[7] = 0;
  Fixed_Zero(param_1 + 0x13);
  Fixed_Zero(param_1 + 0x14);
  Color565_Ctor((undefined1 *)(param_1 + 0x15));
  param_1[0x16] = 0x7fff0000;
  uVar1 = ScreenDescriptor_GetWidth(param_2);
  *param_1 = uVar1;
  uVar1 = ScreenDescriptor_GetHeight((int)param_2);
  param_1[1] = uVar1;
  uVar1 = *(undefined4 *)(PTR_PTR_000d4890 + 4);
  param_1[0x17] = *(undefined4 *)PTR_PTR_000d4890;
  param_1[0x18] = uVar1;
  uVar1 = *(undefined4 *)(PTR_PTR_000d4894 + 4);
  param_1[0x19] = *(undefined4 *)PTR_PTR_000d4894;
  param_1[0x1a] = uVar1;
  uVar1 = *(undefined4 *)(PTR_PTR_000d4898 + 4);
  param_1[0x1b] = *(undefined4 *)PTR_PTR_000d4898;
  param_1[0x1c] = uVar1;
  uVar1 = *(undefined4 *)(PTR_PTR_000d489c + 4);
  param_1[0x1d] = *(undefined4 *)PTR_PTR_000d489c;
  param_1[0x1e] = uVar1;
  uVar1 = *(undefined4 *)(PTR_PTR_000d48a0 + 4);
  param_1[0x1f] = *(undefined4 *)PTR_PTR_000d48a0;
  param_1[0x20] = uVar1;
  uVar1 = *(undefined4 *)(PTR_PTR_000d48a4 + 4);
  param_1[0x21] = *(undefined4 *)PTR_PTR_000d48a4;
  param_1[0x22] = uVar1;
  uVar1 = *(undefined4 *)(PTR_PTR_000d48a8 + 4);
  param_1[0x23] = *(undefined4 *)PTR_PTR_000d48a8;
  param_1[0x24] = uVar1;
  uVar1 = *(undefined4 *)(PTR_PTR_000d48ac + 4);
  param_1[0x25] = *(undefined4 *)PTR_PTR_000d48ac;
  param_1[0x26] = uVar1;
  uVar1 = *(undefined4 *)(PTR_PTR_000d48b0 + 4);
  param_1[0x27] = *(undefined4 *)PTR_PTR_000d48b0;
  param_1[0x28] = uVar1;
  uVar1 = *(undefined4 *)(PTR_PTR_000d48b4 + 4);
  param_1[0x29] = *(undefined4 *)PTR_PTR_000d48b4;
  param_1[0x2a] = uVar1;
  uVar1 = *(undefined4 *)(PTR_PTR_000d48b8 + 4);
  param_1[0x2b] = *(undefined4 *)PTR_PTR_000d48b8;
  param_1[0x2c] = uVar1;
  uVar1 = *(undefined4 *)(PTR_PTR_000d48bc + 4);
  param_1[0x2d] = *(undefined4 *)PTR_PTR_000d48bc;
  param_1[0x2e] = uVar1;
  uVar1 = *(undefined4 *)(PTR_PTR_000d48c0 + 4);
  param_1[0x2f] = *(undefined4 *)PTR_PTR_000d48c0;
  param_1[0x30] = uVar1;
  uVar1 = *(undefined4 *)(PTR_PTR_000d48c4 + 4);
  param_1[0x31] = *(undefined4 *)PTR_PTR_000d48c4;
  param_1[0x32] = uVar1;
  uVar1 = *(undefined4 *)(PTR_PTR_000d48c8 + 4);
  param_1[0x33] = *(undefined4 *)PTR_PTR_000d48c8;
  param_1[0x34] = uVar1;
  uVar1 = *(undefined4 *)(PTR_PTR_000d48cc + 4);
  param_1[0x35] = *(undefined4 *)PTR_PTR_000d48cc;
  param_1[0x36] = uVar1;
  uVar1 = *(undefined4 *)(PTR_PTR_000d48d0 + 4);
  param_1[0x37] = *(undefined4 *)PTR_PTR_000d48d0;
  param_1[0x38] = uVar1;
  uVar1 = *(undefined4 *)(PTR_PTR_000d48d4 + 4);
  param_1[0x39] = *(undefined4 *)PTR_PTR_000d48d4;
  param_1[0x3a] = uVar1;
  uVar1 = *(undefined4 *)(PTR_PTR_000d48d8 + 4);
  param_1[0x3b] = *(undefined4 *)PTR_PTR_000d48d8;
  param_1[0x3c] = uVar1;
  uVar1 = *(undefined4 *)(PTR_PTR_000d48dc + 4);
  param_1[0x3d] = *(undefined4 *)PTR_PTR_000d48dc;
  param_1[0x3e] = uVar1;
  uVar1 = *(undefined4 *)(PTR_PTR_000d48e0 + 4);
  param_1[0x3f] = *(undefined4 *)PTR_PTR_000d48e0;
  param_1[0x40] = uVar1;
  uVar1 = *(undefined4 *)(PTR_PTR_000d48e4 + 4);
  param_1[0x41] = *(undefined4 *)PTR_PTR_000d48e4;
  param_1[0x42] = uVar1;
  uVar1 = *(undefined4 *)(PTR_PTR_000d48e8 + 4);
  param_1[0x43] = *(undefined4 *)PTR_PTR_000d48e8;
  param_1[0x44] = uVar1;
  uVar1 = *(undefined4 *)(PTR_PTR_000d48ec + 4);
  param_1[0x45] = *(undefined4 *)PTR_PTR_000d48ec;
  param_1[0x46] = uVar1;
  uVar1 = *(undefined4 *)(PTR_PTR_000d48f0 + 4);
  param_1[0x47] = *(undefined4 *)PTR_PTR_000d48f0;
  param_1[0x48] = uVar1;
  uVar1 = *(undefined4 *)(PTR_PTR_000d48f4 + 4);
  param_1[0x49] = *(undefined4 *)PTR_PTR_000d48f4;
  param_1[0x4a] = uVar1;
  return param_1;
}


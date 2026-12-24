// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0012c47c
// Existing name: Quaternion_ToMatrix
// Exact native signature: Matrix4 * __stdcall Quaternion_ToMatrix(Vec4 * quaternion, Matrix4 * output)
// Body: 0x0012c47c..0x0012c9d7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 230, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:230", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000111e4", "name": "FixedAdd"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "00011608", "name": "FixedSubtract"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "00011348", "name": "Fixed_Zero"}]
// refs: ["0x00008000", "0x00010000", "0x00010d60", "0x00010d98", "0x00011158", "0x000111e4", "0x00011348", "0x00011608", "0x00020000"]


// Quaternion to matrix. Native argument order quaternion,output. Doubled products and homogeneous
// zero/one entries are stored in native matrix order.

Matrix4 * Quaternion_ToMatrix(Vec4 *quaternion,Matrix4 *output)

{
  undefined4 uStack_e4;
  undefined4 uStack_e0;
  undefined4 uStack_dc;
  undefined4 uStack_d8;
  undefined4 uStack_d4;
  undefined4 uStack_d0;
  undefined4 uStack_cc;
  int local_c8;
  int iStack_c4;
  int local_c0;
  undefined4 local_bc;
  int local_b8;
  int local_b4;
  int local_b0;
  int iStack_ac;
  int local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  int local_9c;
  int local_98;
  int iStack_94;
  int local_90;
  int local_8c;
  int local_88;
  int local_84;
  int local_80;
  int local_7c;
  int local_78;
  int local_74;
  int local_70;
  int local_6c;
  int iStack_68;
  int local_64;
  int iStack_60;
  int local_5c;
  int iStack_58;
  int local_54;
  int iStack_50;
  int iStack_4c;
  int iStack_48;
  int iStack_44;
  int iStack_40;
  int iStack_3c;
  int iStack_38;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  int iStack_28;
  int iStack_24;
  Matrix4 *local_20;
  Vec4 *local_1c;
  
  local_20 = output;
  local_1c = quaternion;
  Fixed_Zero(&iStack_24);
  Fixed_Zero(&iStack_28);
  Fixed_Zero(&iStack_2c);
  Fixed_Zero(&iStack_30);
  Fixed_Zero(&iStack_34);
  Fixed_Zero(&iStack_38);
  Fixed_Zero(&iStack_3c);
  Fixed_Zero(&iStack_40);
  Fixed_Zero(&iStack_44);
  Fixed_Zero(&iStack_48);
  Fixed_Zero(&iStack_4c);
  Fixed_Zero(&iStack_50);
  Fixed_Set(&iStack_58,0x20000);
  local_54 = FixedMultiply(&iStack_58,&local_1c->nX);
  Fixed_Copy(&iStack_24,&local_54);
  Fixed_Set(&iStack_60,0x20000);
  local_5c = FixedMultiply(&iStack_60,&local_1c->nY);
  Fixed_Copy(&iStack_28,&local_5c);
  Fixed_Set(&iStack_68,0x20000);
  local_64 = FixedMultiply(&iStack_68,&local_1c->nZ);
  Fixed_Copy(&iStack_2c,&local_64);
  local_6c = FixedMultiply(&local_1c->nW,&iStack_24);
  Fixed_Copy(&iStack_30,&local_6c);
  local_70 = FixedMultiply(&local_1c->nW,&iStack_28);
  Fixed_Copy(&iStack_34,&local_70);
  local_74 = FixedMultiply(&local_1c->nW,&iStack_2c);
  Fixed_Copy(&iStack_38,&local_74);
  local_78 = FixedMultiply(&local_1c->nX,&iStack_24);
  Fixed_Copy(&iStack_3c,&local_78);
  local_7c = FixedMultiply(&local_1c->nX,&iStack_28);
  Fixed_Copy(&iStack_40,&local_7c);
  local_80 = FixedMultiply(&local_1c->nX,&iStack_2c);
  Fixed_Copy(&iStack_44,&local_80);
  local_84 = FixedMultiply(&local_1c->nY,&iStack_28);
  Fixed_Copy(&iStack_48,&local_84);
  local_88 = FixedMultiply(&local_1c->nY,&iStack_2c);
  Fixed_Copy(&iStack_4c,&local_88);
  local_8c = FixedMultiply(&local_1c->nZ,&iStack_2c);
  Fixed_Copy(&iStack_50,&local_8c);
  Fixed_Set(&iStack_94,0x10000);
  local_98 = FixedAdd(&iStack_48,&iStack_50);
  local_90 = FixedSubtract(&iStack_94,&local_98);
  Fixed_Copy(local_20->aValues,&local_90);
  local_9c = FixedSubtract(&iStack_40,&iStack_38);
  Fixed_Copy(local_20->aValues + 4,&local_9c);
  local_a0 = FixedAdd(&iStack_44,&iStack_34);
  Fixed_Copy(local_20->aValues + 8,&local_a0);
  local_a4 = FixedAdd(&iStack_40,&iStack_38);
  Fixed_Copy(local_20->aValues + 1,&local_a4);
  Fixed_Set(&iStack_ac,0x10000);
  local_b0 = FixedAdd(&iStack_3c,&iStack_50);
  local_a8 = FixedSubtract(&iStack_ac,&local_b0);
  Fixed_Copy(local_20->aValues + 5,&local_a8);
  local_b4 = FixedSubtract(&iStack_4c,&iStack_30);
  Fixed_Copy(local_20->aValues + 9,&local_b4);
  local_b8 = FixedSubtract(&iStack_44,&iStack_34);
  Fixed_Copy(local_20->aValues + 2,&local_b8);
  local_bc = FixedAdd(&iStack_4c,&iStack_30);
  Fixed_Copy(local_20->aValues + 6,&local_bc);
  Fixed_Set(&iStack_c4,0x10000);
  local_c8 = FixedAdd(&iStack_3c,&iStack_48);
  local_c0 = FixedSubtract(&iStack_c4,&local_c8);
  Fixed_Copy(local_20->aValues + 10,&local_c0);
  Fixed_Set(&uStack_cc,0);
  Fixed_Copy(local_20->aValues + 0xc,&uStack_cc);
  Fixed_Set(&uStack_d0,0);
  Fixed_Copy(local_20->aValues + 0xd,&uStack_d0);
  Fixed_Set(&uStack_d4,0);
  Fixed_Copy(local_20->aValues + 0xe,&uStack_d4);
  Fixed_Set(&uStack_d8,0);
  Fixed_Copy(local_20->aValues + 3,&uStack_d8);
  Fixed_Set(&uStack_dc,0);
  Fixed_Copy(local_20->aValues + 7,&uStack_dc);
  Fixed_Set(&uStack_e0,0);
  Fixed_Copy(local_20->aValues + 0xb,&uStack_e0);
  Fixed_Set(&uStack_e4,0x10000);
  Fixed_Copy(local_20->aValues + 0xf,&uStack_e4);
  return local_20;
}


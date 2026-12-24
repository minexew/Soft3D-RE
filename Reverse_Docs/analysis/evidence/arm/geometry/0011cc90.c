// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0011cc90
// Existing name: Matrix4_Invert3x3
// Exact native signature: Matrix4 * __stdcall Matrix4_Invert3x3(Matrix4 * output, Matrix4 * input)
// Body: 0x0011cc90..0x0011d2d3
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000b5144", "name": "Renderer_PrepareDrawState"}]
// callees: [{"address": "0001155c", "name": "FixedAbs"}, {"address": "000111e4", "name": "FixedAdd"}, {"address": "0001deac", "name": "FixedDivide"}, {"address": "0001de6c", "name": "FixedLess"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "00011608", "name": "FixedSubtract"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "00011348", "name": "Fixed_Zero"}, {"address": "00022184", "name": "Matrix4_Copy"}]
// refs: ["0x00008000", "0x00010000", "0x00010d60", "0x00010d98", "0x00011158", "0x000111e4", "0x00011348", "0x0001155c", "0x00011608", "0x0001de6c", "0x0001deac", "0x00022184", "0x0011cef8", "0x0011d2c8"]


// Matrix4 Inverse3x3. Wrapped determinant and abs(det)<0x28f copy input; otherwise writes only
// upper-left nine outputs. Other seven native outputs retain caller storage.

Matrix4 * Matrix4_Invert3x3(Matrix4 *output,Matrix4 *input)

{
  bool bVar1;
  Matrix4 *local_104;
  int local_100;
  int local_fc;
  int local_f8;
  int local_f4;
  int local_f0;
  int local_ec;
  int local_e8;
  int local_e4;
  int local_e0;
  int local_dc;
  int local_d8;
  int local_d4;
  int local_d0;
  int local_cc;
  int local_c8;
  int local_c4;
  int local_c0;
  int local_bc;
  int local_b8;
  int local_b4;
  int local_b0;
  int local_ac;
  int local_a8;
  int local_a4;
  int local_a0;
  int local_9c;
  int local_98;
  int iStack_94;
  int local_90;
  int iStack_8c;
  int local_88;
  int local_84;
  int local_80;
  int local_7c;
  int local_78;
  undefined4 local_74;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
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
  Matrix4 *local_1c;
  
  local_20 = input;
  local_1c = output;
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
  local_54 = FixedMultiply(local_20->aValues + 5,local_20->aValues + 10);
  local_58 = FixedMultiply(local_20->aValues + 6,local_20->aValues + 9);
  local_50 = FixedSubtract(&local_54,&local_58);
  Fixed_Copy(&iStack_24,&local_50);
  local_60 = FixedMultiply(local_20->aValues + 6,local_20->aValues + 8);
  local_64 = FixedMultiply(local_20->aValues + 4,local_20->aValues + 10);
  local_5c = FixedSubtract(&local_60,&local_64);
  Fixed_Copy(&iStack_30,&local_5c);
  local_6c = FixedMultiply(local_20->aValues + 4,local_20->aValues + 9);
  local_70 = FixedMultiply(local_20->aValues + 5,local_20->aValues + 8);
  local_68 = FixedSubtract(&local_6c,&local_70);
  Fixed_Copy(&iStack_3c,&local_68);
  local_7c = FixedMultiply(local_20->aValues,&iStack_24);
  local_80 = FixedMultiply(local_20->aValues + 1,&iStack_30);
  local_78 = FixedAdd(&local_7c,&local_80);
  local_84 = FixedMultiply(local_20->aValues + 2,&iStack_3c);
  local_74 = FixedAdd(&local_78,&local_84);
  Fixed_Copy(&iStack_48,&local_74);
  local_88 = FixedAbs(&iStack_48);
  Fixed_Set(&iStack_8c,0x28f);
  bVar1 = FixedLess(&local_88,&iStack_8c);
  if (bVar1) {
    Matrix4_Copy(local_1c,local_20);
    local_104 = local_1c;
  }
  else {
    Fixed_Set(&iStack_94,0x10000);
    local_90 = FixedDivide(&iStack_94,&iStack_48);
    Fixed_Copy(&iStack_4c,&local_90);
    local_9c = FixedMultiply(local_20->aValues + 2,local_20->aValues + 9);
    local_a0 = FixedMultiply(local_20->aValues + 1,local_20->aValues + 10);
    local_98 = FixedSubtract(&local_9c,&local_a0);
    Fixed_Copy(&iStack_28,&local_98);
    local_a8 = FixedMultiply(local_20->aValues + 1,local_20->aValues + 6);
    local_ac = FixedMultiply(local_20->aValues + 2,local_20->aValues + 5);
    local_a4 = FixedSubtract(&local_a8,&local_ac);
    Fixed_Copy(&iStack_2c,&local_a4);
    local_b4 = FixedMultiply(local_20->aValues,local_20->aValues + 10);
    local_b8 = FixedMultiply(local_20->aValues + 2,local_20->aValues + 8);
    local_b0 = FixedSubtract(&local_b4,&local_b8);
    Fixed_Copy(&iStack_34,&local_b0);
    local_c0 = FixedMultiply(local_20->aValues + 2,local_20->aValues + 4);
    local_c4 = FixedMultiply(local_20->aValues,local_20->aValues + 6);
    local_bc = FixedSubtract(&local_c0,&local_c4);
    Fixed_Copy(&iStack_38,&local_bc);
    local_cc = FixedMultiply(local_20->aValues + 1,local_20->aValues + 8);
    local_d0 = FixedMultiply(local_20->aValues,local_20->aValues + 9);
    local_c8 = FixedSubtract(&local_cc,&local_d0);
    Fixed_Copy(&iStack_40,&local_c8);
    local_d8 = FixedMultiply(local_20->aValues,local_20->aValues + 5);
    local_dc = FixedMultiply(local_20->aValues + 1,local_20->aValues + 4);
    local_d4 = FixedSubtract(&local_d8,&local_dc);
    Fixed_Copy(&iStack_44,&local_d4);
    local_e0 = FixedMultiply(&iStack_24,&iStack_4c);
    Fixed_Copy(local_1c->aValues,&local_e0);
    local_e4 = FixedMultiply(&iStack_28,&iStack_4c);
    Fixed_Copy(local_1c->aValues + 1,&local_e4);
    local_e8 = FixedMultiply(&iStack_2c,&iStack_4c);
    Fixed_Copy(local_1c->aValues + 2,&local_e8);
    local_ec = FixedMultiply(&iStack_30,&iStack_4c);
    Fixed_Copy(local_1c->aValues + 4,&local_ec);
    local_f0 = FixedMultiply(&iStack_34,&iStack_4c);
    Fixed_Copy(local_1c->aValues + 5,&local_f0);
    local_f4 = FixedMultiply(&iStack_38,&iStack_4c);
    Fixed_Copy(local_1c->aValues + 6,&local_f4);
    local_f8 = FixedMultiply(&iStack_3c,&iStack_4c);
    Fixed_Copy(local_1c->aValues + 8,&local_f8);
    local_fc = FixedMultiply(&iStack_40,&iStack_4c);
    Fixed_Copy(local_1c->aValues + 9,&local_fc);
    local_100 = FixedMultiply(&iStack_44,&iStack_4c);
    Fixed_Copy(local_1c->aValues + 10,&local_100);
    local_104 = local_1c;
  }
  return local_104;
}


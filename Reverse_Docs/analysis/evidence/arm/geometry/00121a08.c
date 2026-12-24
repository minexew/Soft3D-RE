// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00121a08
// Existing name: Matrix4_SetOrthoNegativeDepth
// Exact native signature: Matrix4 * __stdcall Matrix4_SetOrthoNegativeDepth(Matrix4 * output, int width, int height, int nearDistance, int farDistance)
// Body: 0x00121a08..0x00121cc7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "0001deac", "name": "FixedDivide"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "00011608", "name": "FixedSubtract"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}]
// refs: ["0x00008000", "0x00010000", "0x00010d60", "0x00010d98", "0x00011158", "0x00011608", "0x0001deac", "0x00020000"]


// Negative-depth orthographic factory: 1/(near-far), translation near*depth; XY same as ordinary
// orthographic.

Matrix4 * Matrix4_SetOrthoNegativeDepth
                    (Matrix4 *output,int width,int height,int nearDistance,int farDistance)

{
  undefined4 uStack_78;
  int local_74;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  int iStack_54;
  int local_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  int iStack_3c;
  int local_38;
  int local_34;
  int iStack_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  Matrix4 *local_1c;
  
  local_28 = nearDistance;
  local_24 = height;
  local_20 = width;
  local_1c = output;
  Fixed_Set(&iStack_30,0x10000);
  local_34 = FixedSubtract(&local_28,&farDistance);
  local_2c = FixedDivide(&iStack_30,&local_34);
  Fixed_Set(&iStack_3c,0x20000);
  local_38 = FixedDivide(&iStack_3c,&local_20);
  Fixed_Copy(local_1c->aValues,&local_38);
  Fixed_Set(&uStack_40,0);
  Fixed_Copy(local_1c->aValues + 1,&uStack_40);
  Fixed_Set(&uStack_44,0);
  Fixed_Copy(local_1c->aValues + 2,&uStack_44);
  Fixed_Set(&uStack_48,0);
  Fixed_Copy(local_1c->aValues + 3,&uStack_48);
  Fixed_Set(&uStack_4c,0);
  Fixed_Copy(local_1c->aValues + 4,&uStack_4c);
  Fixed_Set(&iStack_54,0x20000);
  local_50 = FixedDivide(&iStack_54,&local_24);
  Fixed_Copy(local_1c->aValues + 5,&local_50);
  Fixed_Set(&uStack_58,0);
  Fixed_Copy(local_1c->aValues + 6,&uStack_58);
  Fixed_Set(&uStack_5c,0);
  Fixed_Copy(local_1c->aValues + 7,&uStack_5c);
  Fixed_Set(&uStack_60,0);
  Fixed_Copy(local_1c->aValues + 8,&uStack_60);
  Fixed_Set(&uStack_64,0);
  Fixed_Copy(local_1c->aValues + 9,&uStack_64);
  Fixed_Copy(local_1c->aValues + 10,&local_2c);
  Fixed_Set(&uStack_68,0);
  Fixed_Copy(local_1c->aValues + 0xb,&uStack_68);
  Fixed_Set(&uStack_6c,0);
  Fixed_Copy(local_1c->aValues + 0xc,&uStack_6c);
  Fixed_Set(&uStack_70,0);
  Fixed_Copy(local_1c->aValues + 0xd,&uStack_70);
  local_74 = FixedMultiply(&local_2c,&local_28);
  Fixed_Copy(local_1c->aValues + 0xe,&local_74);
  Fixed_Set(&uStack_78,0x10000);
  Fixed_Copy(local_1c->aValues + 0xf,&uStack_78);
  return local_1c;
}


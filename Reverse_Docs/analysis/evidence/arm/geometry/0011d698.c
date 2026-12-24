// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0011d698
// Existing name: Matrix4_SetTranslation
// Exact native signature: Matrix4 * __stdcall Matrix4_SetTranslation(Matrix4 * output, Fixed x, Fixed y, Fixed z)
// Body: 0x0011d698..0x0011d8d3
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}]
// refs: ["0x00008000", "0x00010000", "0x00010d60", "0x00010d98"]


// Matrix4 translation factory (formerly mislabeled Identity). Identity with x,y,z in entries
// 12,13,14.

Matrix4 * Matrix4_SetTranslation(Matrix4 *output,Fixed x,Fixed y,Fixed z)

{
  undefined4 uStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  Fixed local_20;
  Fixed local_1c;
  Fixed local_18;
  Matrix4 *local_14;
  
  local_20 = z;
  local_1c = y;
  local_18 = x;
  local_14 = output;
  Fixed_Set(&uStack_24,0x10000);
  Fixed_Copy(local_14->aValues,&uStack_24);
  Fixed_Set(&uStack_28,0);
  Fixed_Copy(local_14->aValues + 1,&uStack_28);
  Fixed_Set(&uStack_2c,0);
  Fixed_Copy(local_14->aValues + 2,&uStack_2c);
  Fixed_Set(&uStack_30,0);
  Fixed_Copy(local_14->aValues + 3,&uStack_30);
  Fixed_Set(&uStack_34,0);
  Fixed_Copy(local_14->aValues + 4,&uStack_34);
  Fixed_Set(&uStack_38,0x10000);
  Fixed_Copy(local_14->aValues + 5,&uStack_38);
  Fixed_Set(&uStack_3c,0);
  Fixed_Copy(local_14->aValues + 6,&uStack_3c);
  Fixed_Set(&uStack_40,0);
  Fixed_Copy(local_14->aValues + 7,&uStack_40);
  Fixed_Set(&uStack_44,0);
  Fixed_Copy(local_14->aValues + 8,&uStack_44);
  Fixed_Set(&uStack_48,0);
  Fixed_Copy(local_14->aValues + 9,&uStack_48);
  Fixed_Set(&uStack_4c,0x10000);
  Fixed_Copy(local_14->aValues + 10,&uStack_4c);
  Fixed_Set(&uStack_50,0);
  Fixed_Copy(local_14->aValues + 0xb,&uStack_50);
  Fixed_Copy(local_14->aValues + 0xc,&local_18);
  Fixed_Copy(local_14->aValues + 0xd,&local_1c);
  Fixed_Copy(local_14->aValues + 0xe,&local_20);
  Fixed_Set(&uStack_54,0x10000);
  Fixed_Copy(local_14->aValues + 0xf,&uStack_54);
  return local_14;
}


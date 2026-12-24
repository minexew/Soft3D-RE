// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x001223ac
// Existing name: Matrix4_SetPerspectiveTanPositiveDepth
// Exact native signature: Matrix4 * __stdcall Matrix4_SetPerspectiveTanPositiveDepth(Matrix4 * output, short angle, Fixed aspectRatio, Fixed nearDistance, Fixed farDistance)
// Body: 0x001223ac..0x00122673
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000fc8c0", "name": "Camera_Ctor"}, {"address": "000fc238", "name": "Camera_CtorDuplicate"}, {"address": "000fd138", "name": "Camera_SetProjection"}, {"address": "000b0454", "name": "Renderer_ctor"}]
// callees: [{"address": "0001deac", "name": "FixedDivide"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "000116c8", "name": "FixedNegate"}, {"address": "00011608", "name": "FixedSubtract"}, {"address": "001240e8", "name": "FixedTanDuplicate"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}]
// refs: ["0x00008000", "0x00010000", "0x00010d60", "0x00010d98", "0x00011158", "0x00011608", "0x000116c8", "0x0001deac", "0x001240e8"]


// Positive-depth tangent/aspect perspective factory used by Camera. scaleY=1/tan(angle/2),
// scaleX=scaleY/aspect, depth=far/(far-near), m11=+1, m14=-near*depth. Distinct from 0x00122674.

Matrix4 * Matrix4_SetPerspectiveTanPositiveDepth
                    (Matrix4 *output,short angle,Fixed aspectRatio,Fixed nearDistance,
                    Fixed farDistance)

{
  undefined4 uStack_78;
  int local_74;
  int local_70;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int iStack_30;
  int local_2c;
  Fixed local_28;
  Fixed local_24;
  short local_1e;
  Matrix4 *local_1c;
  
  local_28 = nearDistance;
  local_24 = aspectRatio;
  local_1e = angle;
  local_1c = output;
  Fixed_Set(&iStack_30,0x10000);
  local_34 = FixedTanDuplicate(local_1e >> 1);
  local_2c = FixedDivide(&iStack_30,&local_34);
  local_38 = FixedDivide(&local_2c,&local_24);
  local_40 = FixedSubtract(&farDistance,&local_28);
  local_3c = FixedDivide(&farDistance,&local_40);
  Fixed_Copy(local_1c->aValues,&local_38);
  Fixed_Set(&uStack_44,0);
  Fixed_Copy(local_1c->aValues + 1,&uStack_44);
  Fixed_Set(&uStack_48,0);
  Fixed_Copy(local_1c->aValues + 2,&uStack_48);
  Fixed_Set(&uStack_4c,0);
  Fixed_Copy(local_1c->aValues + 3,&uStack_4c);
  Fixed_Set(&uStack_50,0);
  Fixed_Copy(local_1c->aValues + 4,&uStack_50);
  Fixed_Copy(local_1c->aValues + 5,&local_2c);
  Fixed_Set(&uStack_54,0);
  Fixed_Copy(local_1c->aValues + 6,&uStack_54);
  Fixed_Set(&uStack_58,0);
  Fixed_Copy(local_1c->aValues + 7,&uStack_58);
  Fixed_Set(&uStack_5c,0);
  Fixed_Copy(local_1c->aValues + 8,&uStack_5c);
  Fixed_Set(&uStack_60,0);
  Fixed_Copy(local_1c->aValues + 9,&uStack_60);
  Fixed_Copy(local_1c->aValues + 10,&local_3c);
  Fixed_Set(&uStack_64,0x10000);
  Fixed_Copy(local_1c->aValues + 0xb,&uStack_64);
  Fixed_Set(&uStack_68,0);
  Fixed_Copy(local_1c->aValues + 0xc,&uStack_68);
  Fixed_Set(&uStack_6c,0);
  Fixed_Copy(local_1c->aValues + 0xd,&uStack_6c);
  local_74 = FixedNegate(&local_28);
  local_70 = FixedMultiply(&local_74,&local_3c);
  Fixed_Copy(local_1c->aValues + 0xe,&local_70);
  Fixed_Set(&uStack_78,0);
  Fixed_Copy(local_1c->aValues + 0xf,&uStack_78);
  return local_1c;
}


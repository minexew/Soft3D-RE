// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000b3bb4
// Existing name: Renderer_ProjectPoint
// Exact native signature: bool __stdcall Renderer_ProjectPoint(Renderer * this, Vec3 * output, Vec3 * input)
// Body: 0x000b3bb4..0x000b3f33
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000ee7f8", "name": "Lensflare_Render"}]
// callees: [{"address": "000111e4", "name": "FixedAdd"}, {"address": "0001deac", "name": "FixedDivide"}, {"address": "0001de6c", "name": "FixedLess"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "00011230", "name": "FixedShiftRight"}, {"address": "00011608", "name": "FixedSubtract"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "00075c20", "name": "Fixed_ShiftRightAssign"}]
// refs: ["0x00008000", "0x00010000", "0x00010d60", "0x00010d98", "0x00011158", "0x000111e4", "0x00011230", "0x00011608", "0x0001de6c", "0x0001deac", "0x00075c20", "0x000b3cb0"]


// Project input with viewProjection only, without the current model matrix. X/Y use rows 0/1 and
// depth is homogeneous W from row 3, not row-2 Z. Each XYZ dot product uses three separate
// FixedMultiply calls and adds (not one 64-bit accumulation). Reject W<1.0, compute 0x1000000/W,
// apply viewport scales and adjusted centers, and store reciprocal depth >>8.

bool Renderer_ProjectPoint(Renderer *this,Vec3 *output,Vec3 *input)

{
  bool bVar1;
  int local_98;
  int local_94;
  int local_90;
  int local_8c;
  int local_88;
  int local_84;
  int local_80;
  undefined4 local_7c;
  int iStack_78;
  int local_74;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  undefined4 local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  undefined4 local_44;
  int iStack_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  undefined4 local_28;
  Vec3 *local_24;
  Vec3 *local_20;
  Renderer *local_1c;
  
  local_24 = input;
  local_20 = output;
  local_1c = this;
  local_34 = FixedMultiply((int *)(this->aState + 0x110),&input->nX);
  local_38 = FixedMultiply((int *)(local_1c->aState + 0x120),&local_24->nY);
  local_30 = FixedAdd(&local_34,&local_38);
  local_3c = FixedMultiply((int *)(local_1c->aState + 0x130),&local_24->nZ);
  local_2c = FixedAdd(&local_30,&local_3c);
  local_28 = FixedAdd(&local_2c,(int *)(local_1c->aState + 0x140));
  Fixed_Copy(&local_20->nZ,&local_28);
  Fixed_Set(&iStack_40,0x10000);
  bVar1 = FixedLess(&local_20->nZ,&iStack_40);
  if (!bVar1) {
    local_50 = FixedMultiply((int *)(local_1c->aState + 0x104),&local_24->nX);
    local_54 = FixedMultiply((int *)(local_1c->aState + 0x114),&local_24->nY);
    local_4c = FixedAdd(&local_50,&local_54);
    local_58 = FixedMultiply((int *)(local_1c->aState + 0x124),&local_24->nZ);
    local_48 = FixedAdd(&local_4c,&local_58);
    local_44 = FixedAdd(&local_48,(int *)(local_1c->aState + 0x134));
    Fixed_Copy(&local_20->nX,&local_44);
    local_68 = FixedMultiply((int *)(local_1c->aState + 0x108),&local_24->nX);
    local_6c = FixedMultiply((int *)(local_1c->aState + 0x118),&local_24->nY);
    local_64 = FixedAdd(&local_68,&local_6c);
    local_70 = FixedMultiply((int *)(local_1c->aState + 0x128),&local_24->nZ);
    local_60 = FixedAdd(&local_64,&local_70);
    local_5c = FixedAdd(&local_60,(int *)(local_1c->aState + 0x138));
    Fixed_Copy(&local_20->nY,&local_5c);
    Fixed_Set(&iStack_78,0x1000000);
    local_74 = FixedDivide(&iStack_78,&local_20->nZ);
    Fixed_Copy(&local_20->nZ,&local_74);
    local_88 = FixedMultiply(&local_20->nX,&local_20->nZ);
    local_84 = FixedShiftRight(&local_88,8);
    local_80 = FixedMultiply(&local_84,(int *)(local_1c->aState + 0x19c));
    local_7c = FixedAdd((int *)(local_1c->aState + 0x1a4),&local_80);
    Fixed_Copy(&local_20->nX,&local_7c);
    local_98 = FixedMultiply(&local_20->nY,&local_20->nZ);
    local_94 = FixedShiftRight(&local_98,8);
    local_90 = FixedMultiply(&local_94,(int *)(local_1c->aState + 0x1a0));
    local_8c = FixedSubtract((int *)(local_1c->aState + 0x1a8),&local_90);
    Fixed_Copy(&local_20->nY,&local_8c);
    Fixed_ShiftRightAssign(&local_20->nZ,8);
  }
  return !bVar1;
}


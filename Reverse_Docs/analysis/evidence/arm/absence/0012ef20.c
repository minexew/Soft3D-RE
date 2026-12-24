// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0012ef20
// Existing name: PointCloud_ClipBothAllocBroken
// Exact native signature: void __stdcall PointCloud_ClipBothAllocBroken(PointCloud * input, Plane * plane, PointCloud * positive, PointCloud * negative, int epsilon)
// Body: 0x0012ef20..0x0012fb17
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000a7670", "name": "CopyMemory"}, {"address": "000111e4", "name": "FixedAdd"}, {"address": "0001deac", "name": "FixedDivide"}, {"address": "000114dc", "name": "FixedEqual"}, {"address": "0001151c", "name": "FixedGreater"}, {"address": "0001de6c", "name": "FixedLess"}, {"address": "0003e098", "name": "FixedMatrix_GetElementPointer"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "000116c8", "name": "FixedNegate"}, {"address": "00011608", "name": "FixedSubtract"}, {"address": "00010f08", "name": "FixedVec3_Copy"}, {"address": "00013860", "name": "FixedVec3_Zero"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "00011348", "name": "Fixed_Zero"}, {"address": "00081298", "name": "PlaneDistanceToPoint"}, {"address": "0012fefc", "name": "PointCloud_Allocate"}, {"address": "0012ffc8", "name": "PointCloud_Copy"}, {"address": "00139ffc", "name": "__aeabi_idivmod"}, {"address": "0013a08c", "name": "operator_delete_array"}, {"address": "0013a2d4", "name": "operator_new"}, {"address": "00139f4c", "name": "operator_new_array"}]
// refs: ["0x00008000", "0x00010000", "0x00010d60", "0x00010d98", "0x00010f08", "0x00011158", "0x000111e4", "0x00011348", "0x000114dc", "0x0001151c", "0x00011608", "0x000116c8", "0x00013860", "0x0001de6c", "0x0001deac", "0x0003e098", "0x00081298", "0x000a7670", "0x0012efa8", "0x0012efb8", "0x0012efe4", "0x0012f004", "0x0012f0a8", "0x0012f0f0", "0x0012f108", "0x0012f174", "0x0012f208", "0x0012f214", "0x0012f274", "0x0012f280", "0x0012f2dc", "0x0012f2ec", "0x0012f318", "0x0012f36c", "0x0012f37c", "0x0012f3a8", "0x0012f3b8", "0x0012f480", "0x0012f4d8", "0x0012f52c", "0x0012f66c", "0x0012f6b8", "0x0012f700", "0x0012f760", "0x0012f7b4", "0x0012f810", "0x0012f870", "0x0012f8c4", "0x0012f920", "0x0012f998", "0x0012f9a8", "0x0012f9dc", "0x0012fa18", "0x0012fa90", "0x0012fa98", "0x0012fab8", "0x0012fac0", "0x0012fae0", "0x0012fae8", "0x0012fb08", "0x0012fb10", "0x0012fefc", "0x0012ffc8", "0x00139f4c", "0x00139ffc", "0x0013a08c", "0x0013a2d4", "0xffffffd8"]


// Two-sided allocating clip native broken body. Both outputs are lost and leaked; intentionally no
// invented usable portable return semantics.

void PointCloud_ClipBothAllocBroken
               (PointCloud *input,Plane *plane,PointCloud *positive,PointCloud *negative,int epsilon
               )

{
  int iVar1;
  bool bVar2;
  PointCloud *pPVar3;
  int extraout_r1;
  int local_13c;
  undefined4 *local_138;
  int local_128;
  undefined4 *local_124;
  int local_100;
  undefined4 *local_fc;
  int local_ec;
  int local_e8;
  undefined4 local_e4;
  int iStack_e0;
  int local_dc;
  undefined4 local_d8;
  undefined4 uStack_d4;
  int local_d0;
  int local_cc;
  int local_c8;
  undefined4 local_c4;
  int iStack_c0;
  int local_bc;
  undefined4 local_b8;
  undefined4 uStack_b4;
  int local_b0;
  int local_ac;
  int local_a8;
  undefined4 local_a4;
  int iStack_a0;
  int local_9c;
  undefined4 local_98;
  undefined4 uStack_94;
  int local_90;
  int local_8c;
  int local_88;
  Vec3 *local_84;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined4 auStack_78 [3];
  Vec3 *local_6c;
  undefined4 *local_68;
  undefined4 *local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  undefined4 *local_48;
  undefined4 *local_44;
  int local_40 [5];
  int local_2c;
  PointCloud *local_28;
  PointCloud *local_24;
  Plane *local_20;
  PointCloud *local_1c;
  
  local_100 = input->nCount;
  local_2c = local_100 + 4;
  local_40[2] = 0;
  local_40[1] = 0;
  local_40[0] = 0;
  local_28 = negative;
  local_24 = positive;
  local_20 = plane;
  local_1c = input;
  local_44 = operator_new_array(local_2c * 4);
  if (local_44 != (undefined4 *)0x0) {
    local_fc = local_44;
    for (local_100 = local_100 + 3; local_100 != -1; local_100 = local_100 + -1) {
      Fixed_Zero(local_fc);
      local_fc = local_fc + 1;
    }
  }
  local_48 = operator_new_array(local_2c << 2);
  for (local_4c = 0; local_4c < local_1c->nCount; local_4c = local_4c + 1) {
    local_50 = PlaneDistanceToPoint(local_20,local_1c->pPoints + local_4c);
    Fixed_Copy(local_44 + local_4c,&local_50);
    local_54 = FixedMatrix_GetElementPointer(&epsilon);
    bVar2 = FixedGreater(local_44 + local_4c,&local_54);
    if (bVar2) {
      local_48[local_4c] = 1;
    }
    else {
      local_58 = FixedNegate(&epsilon);
      bVar2 = FixedLess(local_44 + local_4c,&local_58);
      if (bVar2) {
        local_48[local_4c] = 2;
      }
      else {
        local_48[local_4c] = 4;
      }
    }
    local_40[local_48[local_4c]] = local_40[local_48[local_4c]] + 1;
  }
  Fixed_Copy(local_44 + local_4c,local_44);
  local_128 = local_2c;
  local_48[local_4c] = *local_48;
  if (local_40[0] == 0) {
    pPVar3 = operator_new(8);
    if (pPVar3 != (PointCloud *)0x0) {
      PointCloud_Copy(pPVar3,local_1c);
    }
  }
  else if (local_40[1] == 0) {
    pPVar3 = operator_new(8);
    if (pPVar3 != (PointCloud *)0x0) {
      PointCloud_Copy(pPVar3,local_1c);
    }
  }
  else {
    local_5c = 0;
    local_60 = 0;
    local_64 = operator_new_array(local_2c * 0xc);
    if (local_64 != (undefined4 *)0x0) {
      local_124 = local_64;
      while (local_128 = local_128 + -1, local_128 != -1) {
        FixedVec3_Zero(local_124);
        local_124 = local_124 + 3;
      }
    }
    local_13c = local_2c;
    local_68 = operator_new_array(local_2c * 0xc);
    if (local_68 != (undefined4 *)0x0) {
      local_138 = local_68;
      while (local_13c = local_13c + -1, local_13c != -1) {
        FixedVec3_Zero(local_138);
        local_138 = local_138 + 3;
      }
    }
    for (local_4c = 0; local_4c < local_1c->nCount; local_4c = local_4c + 1) {
      local_6c = local_1c->pPoints + local_4c;
      if (local_48[local_4c] == 4) {
        iVar1 = local_5c * 3;
        local_5c = local_5c + 1;
        FixedVec3_Copy(local_64 + iVar1,&local_6c->nX);
        iVar1 = local_60 * 3;
        local_60 = local_60 + 1;
        FixedVec3_Copy(local_68 + iVar1,&local_6c->nX);
      }
      else {
        if (local_48[local_4c] == 1) {
          iVar1 = local_5c * 3;
          local_5c = local_5c + 1;
          FixedVec3_Copy(local_64 + iVar1,&local_6c->nX);
        }
        else if (local_48[local_4c] == 2) {
          iVar1 = local_60 * 3;
          local_60 = local_60 + 1;
          FixedVec3_Copy(local_68 + iVar1,&local_6c->nX);
        }
        if ((local_48[local_4c + 1] != 4) && (local_48[local_4c + 1] != local_48[local_4c])) {
          FixedVec3_Zero(&uStack_80);
          pPVar3 = local_1c;
          __aeabi_idivmod(local_4c + 1,local_1c->nCount);
          local_84 = pPVar3->pPoints + extraout_r1;
          local_8c = FixedSubtract(local_44 + local_4c,local_44 + local_4c + 1);
          local_88 = FixedDivide(local_44 + local_4c,&local_8c);
          Fixed_Set(&uStack_94,0x10000);
          local_90 = FixedMatrix_GetElementPointer(&uStack_94);
          bVar2 = FixedEqual((int *)local_20,&local_90);
          if (bVar2) {
            local_98 = FixedNegate(&local_20->nDistance);
            Fixed_Copy(&uStack_80,&local_98);
          }
          else {
            Fixed_Set(&iStack_a0,0x10000);
            local_9c = FixedNegate(&iStack_a0);
            bVar2 = FixedEqual((int *)local_20,&local_9c);
            if (bVar2) {
              Fixed_Copy(&uStack_80,&local_20->nDistance);
            }
            else {
              local_ac = FixedSubtract(&local_84->nX,&local_6c->nX);
              local_a8 = FixedMultiply(&local_88,&local_ac);
              local_a4 = FixedAdd(&local_6c->nX,&local_a8);
              Fixed_Copy(&uStack_80,&local_a4);
            }
          }
          Fixed_Set(&uStack_b4,0x10000);
          local_b0 = FixedMatrix_GetElementPointer(&uStack_b4);
          bVar2 = FixedEqual(&(local_20->vNormal).nY,&local_b0);
          if (bVar2) {
            local_b8 = FixedNegate(&local_20->nDistance);
            Fixed_Copy(&uStack_7c,&local_b8);
          }
          else {
            Fixed_Set(&iStack_c0,0x10000);
            local_bc = FixedNegate(&iStack_c0);
            bVar2 = FixedEqual(&(local_20->vNormal).nY,&local_bc);
            if (bVar2) {
              Fixed_Copy(&uStack_7c,&local_20->nDistance);
            }
            else {
              local_cc = FixedSubtract(&local_84->nY,&local_6c->nY);
              local_c8 = FixedMultiply(&local_88,&local_cc);
              local_c4 = FixedAdd(&local_6c->nY,&local_c8);
              Fixed_Copy(&uStack_7c,&local_c4);
            }
          }
          Fixed_Set(&uStack_d4,0x10000);
          local_d0 = FixedMatrix_GetElementPointer(&uStack_d4);
          bVar2 = FixedEqual(&(local_20->vNormal).nZ,&local_d0);
          if (bVar2) {
            local_d8 = FixedNegate(&local_20->nDistance);
            Fixed_Copy(auStack_78,&local_d8);
          }
          else {
            Fixed_Set(&iStack_e0,0x10000);
            local_dc = FixedNegate(&iStack_e0);
            bVar2 = FixedEqual(&(local_20->vNormal).nZ,&local_dc);
            if (bVar2) {
              Fixed_Copy(auStack_78,&local_20->nDistance);
            }
            else {
              local_ec = FixedSubtract(&local_84->nZ,&local_6c->nZ);
              local_e8 = FixedMultiply(&local_88,&local_ec);
              local_e4 = FixedAdd(&local_6c->nZ,&local_e8);
              Fixed_Copy(auStack_78,&local_e4);
            }
          }
          iVar1 = local_5c * 3;
          local_5c = local_5c + 1;
          FixedVec3_Copy(local_64 + iVar1,&uStack_80);
          iVar1 = local_60 * 3;
          local_60 = local_60 + 1;
          FixedVec3_Copy(local_68 + iVar1,&uStack_80);
        }
      }
    }
    pPVar3 = operator_new(8);
    if (pPVar3 != (PointCloud *)0x0) {
      PointCloud_Allocate(pPVar3,local_5c);
    }
    local_24 = pPVar3;
    pPVar3 = operator_new(8);
    if (pPVar3 != (PointCloud *)0x0) {
      PointCloud_Allocate(pPVar3,local_60);
    }
    local_28 = pPVar3;
    CopyMemory(local_24->pPoints,local_64,local_5c * 0xc);
    CopyMemory(local_28->pPoints,local_68,local_60 * 0xc);
    if (local_44 != (undefined4 *)0x0) {
      if (local_44 != (undefined4 *)0x0) {
        operator_delete_array(local_44);
      }
      local_44 = (undefined4 *)0x0;
    }
    if (local_48 != (undefined4 *)0x0) {
      if (local_48 != (undefined4 *)0x0) {
        operator_delete_array(local_48);
      }
      local_48 = (undefined4 *)0x0;
    }
    if (local_64 != (undefined4 *)0x0) {
      if (local_64 != (undefined4 *)0x0) {
        operator_delete_array(local_64);
      }
      local_64 = (undefined4 *)0x0;
    }
    if ((local_68 != (undefined4 *)0x0) && (local_68 != (undefined4 *)0x0)) {
      operator_delete_array(local_68);
    }
  }
  return;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0012e56c
// Existing name: PointCloud_ClipPositiveAllocBroken
// Exact native signature: void __stdcall PointCloud_ClipPositiveAllocBroken(PointCloud * input, Plane * plane, PointCloud * result, int epsilon)
// Body: 0x0012e56c..0x0012ef1f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000a7670", "name": "CopyMemory"}, {"address": "000111e4", "name": "FixedAdd"}, {"address": "0001deac", "name": "FixedDivide"}, {"address": "000114dc", "name": "FixedEqual"}, {"address": "0001151c", "name": "FixedGreater"}, {"address": "0001de6c", "name": "FixedLess"}, {"address": "0003e098", "name": "FixedMatrix_GetElementPointer"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "000116c8", "name": "FixedNegate"}, {"address": "00011608", "name": "FixedSubtract"}, {"address": "00010f08", "name": "FixedVec3_Copy"}, {"address": "00013860", "name": "FixedVec3_Zero"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "00011348", "name": "Fixed_Zero"}, {"address": "00081298", "name": "PlaneDistanceToPoint"}, {"address": "0012fefc", "name": "PointCloud_Allocate"}, {"address": "0012ffc8", "name": "PointCloud_Copy"}, {"address": "00139ffc", "name": "__aeabi_idivmod"}, {"address": "0013a08c", "name": "operator_delete_array"}, {"address": "0013a2d4", "name": "operator_new"}, {"address": "00139f4c", "name": "operator_new_array"}]
// refs: ["0x00008000", "0x00010000", "0x00010d60", "0x00010d98", "0x00010f08", "0x00011158", "0x000111e4", "0x00011348", "0x000114dc", "0x0001151c", "0x00011608", "0x000116c8", "0x00013860", "0x0001de6c", "0x0001deac", "0x0003e098", "0x00081298", "0x000a7670", "0x0012e5f4", "0x0012e604", "0x0012e630", "0x0012e650", "0x0012e6f4", "0x0012e73c", "0x0012e754", "0x0012e7c0", "0x0012e80c", "0x0012e86c", "0x0012e878", "0x0012e8cc", "0x0012e8dc", "0x0012e908", "0x0012e918", "0x0012e9a8", "0x0012e9fc", "0x0012eb3c", "0x0012eb88", "0x0012ebd0", "0x0012ec30", "0x0012ec84", "0x0012ece0", "0x0012ed40", "0x0012ed94", "0x0012edf0", "0x0012ee2c", "0x0012ee3c", "0x0012ee70", "0x0012eec0", "0x0012eec8", "0x0012eee8", "0x0012eef0", "0x0012ef10", "0x0012ef18", "0x0012fefc", "0x0012ffc8", "0x00139f4c", "0x00139ffc", "0x0013a08c", "0x0013a2d4", "0xffffffd8"]


// Allocating positive clip native broken body. Allocated result is stored only in a dead parameter
// slot and leaked; no usable native returned cloud is claimed.

void PointCloud_ClipPositiveAllocBroken
               (PointCloud *input,Plane *plane,PointCloud *result,int epsilon)

{
  int iVar1;
  bool bVar2;
  PointCloud *pPVar3;
  int extraout_r1;
  int local_118;
  undefined4 *local_114;
  int local_f8;
  undefined4 *local_f4;
  int local_e4;
  int local_e0;
  undefined4 local_dc;
  int iStack_d8;
  int local_d4;
  undefined4 local_d0;
  undefined4 uStack_cc;
  int local_c8;
  int local_c4;
  int local_c0;
  undefined4 local_bc;
  int iStack_b8;
  int local_b4;
  undefined4 local_b0;
  undefined4 uStack_ac;
  int local_a8;
  int local_a4;
  int local_a0;
  undefined4 local_9c;
  int iStack_98;
  int local_94;
  undefined4 local_90;
  undefined4 uStack_8c;
  int local_88;
  int local_84;
  int local_80;
  Vec3 *local_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined4 auStack_70 [3];
  Vec3 *local_64;
  undefined4 *local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  undefined4 *local_48;
  undefined4 *local_44;
  int local_40 [5];
  int local_2c;
  int local_28;
  PointCloud *local_24;
  Plane *local_20;
  PointCloud *local_1c;
  
  local_f8 = input->nCount;
  local_2c = local_f8 + 4;
  local_40[2] = 0;
  local_40[1] = 0;
  local_40[0] = 0;
  local_28 = epsilon;
  local_24 = result;
  local_20 = plane;
  local_1c = input;
  local_44 = operator_new_array(local_2c * 4);
  if (local_44 != (undefined4 *)0x0) {
    local_f4 = local_44;
    for (local_f8 = local_f8 + 3; local_f8 != -1; local_f8 = local_f8 + -1) {
      Fixed_Zero(local_f4);
      local_f4 = local_f4 + 1;
    }
  }
  local_48 = operator_new_array(local_2c << 2);
  for (local_4c = 0; local_4c < local_1c->nCount; local_4c = local_4c + 1) {
    local_50 = PlaneDistanceToPoint(local_20,local_1c->pPoints + local_4c);
    Fixed_Copy(local_44 + local_4c,&local_50);
    local_54 = FixedMatrix_GetElementPointer(&local_28);
    bVar2 = FixedGreater(local_44 + local_4c,&local_54);
    if (bVar2) {
      local_48[local_4c] = 1;
    }
    else {
      local_58 = FixedNegate(&local_28);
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
  local_118 = local_2c;
  local_48[local_4c] = *local_48;
  if (local_40[0] != 0) {
    if (local_40[1] == 0) {
      pPVar3 = operator_new(8);
      if (pPVar3 != (PointCloud *)0x0) {
        PointCloud_Copy(pPVar3,local_1c);
      }
    }
    else {
      local_5c = 0;
      local_60 = operator_new_array(local_2c * 0xc);
      if (local_60 != (undefined4 *)0x0) {
        local_114 = local_60;
        while (local_118 = local_118 + -1, local_118 != -1) {
          FixedVec3_Zero(local_114);
          local_114 = local_114 + 3;
        }
      }
      for (local_4c = 0; local_4c < local_1c->nCount; local_4c = local_4c + 1) {
        local_64 = local_1c->pPoints + local_4c;
        if (local_48[local_4c] == 4) {
          iVar1 = local_5c * 3;
          local_5c = local_5c + 1;
          FixedVec3_Copy(local_60 + iVar1,&local_64->nX);
        }
        else {
          if (local_48[local_4c] == 1) {
            iVar1 = local_5c * 3;
            local_5c = local_5c + 1;
            FixedVec3_Copy(local_60 + iVar1,&local_64->nX);
          }
          if ((local_48[local_4c + 1] != 4) && (local_48[local_4c + 1] != local_48[local_4c])) {
            FixedVec3_Zero(&uStack_78);
            pPVar3 = local_1c;
            __aeabi_idivmod(local_4c + 1,local_1c->nCount);
            local_7c = pPVar3->pPoints + extraout_r1;
            local_84 = FixedSubtract(local_44 + local_4c,local_44 + local_4c + 1);
            local_80 = FixedDivide(local_44 + local_4c,&local_84);
            Fixed_Set(&uStack_8c,0x10000);
            local_88 = FixedMatrix_GetElementPointer(&uStack_8c);
            bVar2 = FixedEqual((int *)local_20,&local_88);
            if (bVar2) {
              local_90 = FixedNegate(&local_20->nDistance);
              Fixed_Copy(&uStack_78,&local_90);
            }
            else {
              Fixed_Set(&iStack_98,0x10000);
              local_94 = FixedNegate(&iStack_98);
              bVar2 = FixedEqual((int *)local_20,&local_94);
              if (bVar2) {
                Fixed_Copy(&uStack_78,&local_20->nDistance);
              }
              else {
                local_a4 = FixedSubtract(&local_7c->nX,&local_64->nX);
                local_a0 = FixedMultiply(&local_80,&local_a4);
                local_9c = FixedAdd(&local_64->nX,&local_a0);
                Fixed_Copy(&uStack_78,&local_9c);
              }
            }
            Fixed_Set(&uStack_ac,0x10000);
            local_a8 = FixedMatrix_GetElementPointer(&uStack_ac);
            bVar2 = FixedEqual(&(local_20->vNormal).nY,&local_a8);
            if (bVar2) {
              local_b0 = FixedNegate(&local_20->nDistance);
              Fixed_Copy(&uStack_74,&local_b0);
            }
            else {
              Fixed_Set(&iStack_b8,0x10000);
              local_b4 = FixedNegate(&iStack_b8);
              bVar2 = FixedEqual(&(local_20->vNormal).nY,&local_b4);
              if (bVar2) {
                Fixed_Copy(&uStack_74,&local_20->nDistance);
              }
              else {
                local_c4 = FixedSubtract(&local_7c->nY,&local_64->nY);
                local_c0 = FixedMultiply(&local_80,&local_c4);
                local_bc = FixedAdd(&local_64->nY,&local_c0);
                Fixed_Copy(&uStack_74,&local_bc);
              }
            }
            Fixed_Set(&uStack_cc,0x10000);
            local_c8 = FixedMatrix_GetElementPointer(&uStack_cc);
            bVar2 = FixedEqual(&(local_20->vNormal).nZ,&local_c8);
            if (bVar2) {
              local_d0 = FixedNegate(&local_20->nDistance);
              Fixed_Copy(auStack_70,&local_d0);
            }
            else {
              Fixed_Set(&iStack_d8,0x10000);
              local_d4 = FixedNegate(&iStack_d8);
              bVar2 = FixedEqual(&(local_20->vNormal).nZ,&local_d4);
              if (bVar2) {
                Fixed_Copy(auStack_70,&local_20->nDistance);
              }
              else {
                local_e4 = FixedSubtract(&local_7c->nZ,&local_64->nZ);
                local_e0 = FixedMultiply(&local_80,&local_e4);
                local_dc = FixedAdd(&local_64->nZ,&local_e0);
                Fixed_Copy(auStack_70,&local_dc);
              }
            }
            iVar1 = local_5c * 3;
            local_5c = local_5c + 1;
            FixedVec3_Copy(local_60 + iVar1,&uStack_78);
          }
        }
      }
      pPVar3 = operator_new(8);
      if (pPVar3 != (PointCloud *)0x0) {
        PointCloud_Allocate(pPVar3,local_5c);
      }
      local_24 = pPVar3;
      CopyMemory(pPVar3->pPoints,local_60,local_5c * 0xc);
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
      if ((local_60 != (undefined4 *)0x0) && (local_60 != (undefined4 *)0x0)) {
        operator_delete_array(local_60);
      }
    }
  }
  return;
}


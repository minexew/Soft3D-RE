// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0012dbd4
// Existing name: PointCloud_ClipPositiveInPlace
// Exact native signature: void __stdcall PointCloud_ClipPositiveInPlace(PointCloud * cloud, Plane * plane, int epsilon)
// Body: 0x0012dbd4..0x0012e56b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000a7670", "name": "CopyMemory"}, {"address": "000111e4", "name": "FixedAdd"}, {"address": "0001deac", "name": "FixedDivide"}, {"address": "000114dc", "name": "FixedEqual"}, {"address": "0001151c", "name": "FixedGreater"}, {"address": "0001de6c", "name": "FixedLess"}, {"address": "0003e098", "name": "FixedMatrix_GetElementPointer"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "000116c8", "name": "FixedNegate"}, {"address": "00011608", "name": "FixedSubtract"}, {"address": "00010f08", "name": "FixedVec3_Copy"}, {"address": "00013860", "name": "FixedVec3_Zero"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "00011348", "name": "Fixed_Zero"}, {"address": "00081298", "name": "PlaneDistanceToPoint"}, {"address": "00139ffc", "name": "__aeabi_idivmod"}, {"address": "0013a08c", "name": "operator_delete_array"}, {"address": "00139f4c", "name": "operator_new_array"}]
// refs: ["0x00008000", "0x00010000", "0x00010d60", "0x00010d98", "0x00010f08", "0x00011158", "0x000111e4", "0x00011348", "0x000114dc", "0x0001151c", "0x00011608", "0x000116c8", "0x00013860", "0x0001de6c", "0x0001deac", "0x0003e098", "0x00081298", "0x000a7670", "0x0012dc58", "0x0012dc68", "0x0012dc94", "0x0012dcb4", "0x0012dd58", "0x0012dda0", "0x0012ddb8", "0x0012de24", "0x0012de9c", "0x0012deac", "0x0012debc", "0x0012df10", "0x0012df20", "0x0012df4c", "0x0012df5c", "0x0012dfec", "0x0012e040", "0x0012e180", "0x0012e1cc", "0x0012e214", "0x0012e274", "0x0012e2c8", "0x0012e324", "0x0012e384", "0x0012e3d8", "0x0012e434", "0x0012e470", "0x0012e480", "0x0012e4b8", "0x0012e4c4", "0x0012e50c", "0x0012e514", "0x0012e534", "0x0012e53c", "0x0012e55c", "0x0012e564", "0x00139f4c", "0x00139ffc", "0x0013a08c"]


// PointCloud positive clip native broken body. Original traversal/intersection arithmetic is
// present, but native output count/copy lifetime is broken; differential valid clouds returned
// count zero. Portable intended usable output is an explicit operability/safety difference.

void PointCloud_ClipPositiveInPlace(PointCloud *cloud,Plane *plane,int epsilon)

{
  int iVar1;
  PointCloud *pPVar2;
  bool bVar3;
  int extraout_r1;
  int local_104;
  undefined4 *local_100;
  int local_f0;
  undefined4 *local_ec;
  int local_dc;
  int local_d8;
  undefined4 local_d4;
  int iStack_d0;
  int local_cc;
  undefined4 local_c8;
  undefined4 uStack_c4;
  int local_c0;
  int local_bc;
  int local_b8;
  undefined4 local_b4;
  int iStack_b0;
  int local_ac;
  undefined4 local_a8;
  undefined4 uStack_a4;
  int local_a0;
  int local_9c;
  int local_98;
  undefined4 local_94;
  int iStack_90;
  int local_8c;
  undefined4 local_88;
  undefined4 uStack_84;
  int local_80;
  int local_7c;
  int local_78;
  Vec3 *local_74;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined4 auStack_68 [3];
  Vec3 *local_5c;
  undefined4 *local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  undefined4 *local_40;
  undefined4 *local_3c;
  int local_38 [4];
  int local_28;
  int local_24;
  Plane *local_20;
  PointCloud *local_1c;
  
  local_f0 = cloud->nCount;
  local_28 = local_f0 + 4;
  local_38[2] = 0;
  local_38[1] = 0;
  local_38[0] = 0;
  local_24 = epsilon;
  local_20 = plane;
  local_1c = cloud;
  local_3c = operator_new_array(local_28 * 4);
  if (local_3c != (undefined4 *)0x0) {
    local_ec = local_3c;
    for (local_f0 = local_f0 + 3; local_f0 != -1; local_f0 = local_f0 + -1) {
      Fixed_Zero(local_ec);
      local_ec = local_ec + 1;
    }
  }
  local_40 = operator_new_array(local_28 << 2);
  for (local_44 = 0; local_44 < local_1c->nCount; local_44 = local_44 + 1) {
    local_48 = PlaneDistanceToPoint(local_20,local_1c->pPoints + local_44);
    Fixed_Copy(local_3c + local_44,&local_48);
    local_4c = FixedMatrix_GetElementPointer(&local_24);
    bVar3 = FixedGreater(local_3c + local_44,&local_4c);
    if (bVar3) {
      local_40[local_44] = 1;
    }
    else {
      local_50 = FixedNegate(&local_24);
      bVar3 = FixedLess(local_3c + local_44,&local_50);
      if (bVar3) {
        local_40[local_44] = 2;
      }
      else {
        local_40[local_44] = 4;
      }
    }
    local_38[local_40[local_44]] = local_38[local_40[local_44]] + 1;
  }
  Fixed_Copy(local_3c + local_44,local_3c);
  local_104 = local_28;
  local_40[local_44] = *local_40;
  if (local_38[0] == 0) {
    local_1c->nCount = 0;
    if (local_1c->pPoints != (Vec3 *)0x0) {
      if (local_1c->pPoints != (Vec3 *)0x0) {
        operator_delete_array(local_1c->pPoints);
      }
      local_1c->pPoints = (Vec3 *)0x0;
    }
  }
  else if (local_38[1] != 0) {
    local_54 = 0;
    local_58 = operator_new_array(local_28 * 0xc);
    if (local_58 != (undefined4 *)0x0) {
      local_100 = local_58;
      while (local_104 = local_104 + -1, local_104 != -1) {
        FixedVec3_Zero(local_100);
        local_100 = local_100 + 3;
      }
    }
    for (local_44 = 0; local_44 < local_1c->nCount; local_44 = local_44 + 1) {
      local_5c = local_1c->pPoints + local_44;
      if (local_40[local_44] == 4) {
        iVar1 = local_54 * 3;
        local_54 = local_54 + 1;
        FixedVec3_Copy(local_58 + iVar1,&local_5c->nX);
      }
      else {
        if (local_40[local_44] == 1) {
          iVar1 = local_54 * 3;
          local_54 = local_54 + 1;
          FixedVec3_Copy(local_58 + iVar1,&local_5c->nX);
        }
        if ((local_40[local_44 + 1] != 4) && (local_40[local_44 + 1] != local_40[local_44])) {
          FixedVec3_Zero(&uStack_70);
          pPVar2 = local_1c;
          __aeabi_idivmod(local_44 + 1,local_1c->nCount);
          local_74 = pPVar2->pPoints + extraout_r1;
          local_7c = FixedSubtract(local_3c + local_44,local_3c + local_44 + 1);
          local_78 = FixedDivide(local_3c + local_44,&local_7c);
          Fixed_Set(&uStack_84,0x10000);
          local_80 = FixedMatrix_GetElementPointer(&uStack_84);
          bVar3 = FixedEqual((int *)local_20,&local_80);
          if (bVar3) {
            local_88 = FixedNegate(&local_20->nDistance);
            Fixed_Copy(&uStack_70,&local_88);
          }
          else {
            Fixed_Set(&iStack_90,0x10000);
            local_8c = FixedNegate(&iStack_90);
            bVar3 = FixedEqual((int *)local_20,&local_8c);
            if (bVar3) {
              Fixed_Copy(&uStack_70,&local_20->nDistance);
            }
            else {
              local_9c = FixedSubtract(&local_74->nX,&local_5c->nX);
              local_98 = FixedMultiply(&local_78,&local_9c);
              local_94 = FixedAdd(&local_5c->nX,&local_98);
              Fixed_Copy(&uStack_70,&local_94);
            }
          }
          Fixed_Set(&uStack_a4,0x10000);
          local_a0 = FixedMatrix_GetElementPointer(&uStack_a4);
          bVar3 = FixedEqual(&(local_20->vNormal).nY,&local_a0);
          if (bVar3) {
            local_a8 = FixedNegate(&local_20->nDistance);
            Fixed_Copy(&uStack_6c,&local_a8);
          }
          else {
            Fixed_Set(&iStack_b0,0x10000);
            local_ac = FixedNegate(&iStack_b0);
            bVar3 = FixedEqual(&(local_20->vNormal).nY,&local_ac);
            if (bVar3) {
              Fixed_Copy(&uStack_6c,&local_20->nDistance);
            }
            else {
              local_bc = FixedSubtract(&local_74->nY,&local_5c->nY);
              local_b8 = FixedMultiply(&local_78,&local_bc);
              local_b4 = FixedAdd(&local_5c->nY,&local_b8);
              Fixed_Copy(&uStack_6c,&local_b4);
            }
          }
          Fixed_Set(&uStack_c4,0x10000);
          local_c0 = FixedMatrix_GetElementPointer(&uStack_c4);
          bVar3 = FixedEqual(&(local_20->vNormal).nZ,&local_c0);
          if (bVar3) {
            local_c8 = FixedNegate(&local_20->nDistance);
            Fixed_Copy(auStack_68,&local_c8);
          }
          else {
            Fixed_Set(&iStack_d0,0x10000);
            local_cc = FixedNegate(&iStack_d0);
            bVar3 = FixedEqual(&(local_20->vNormal).nZ,&local_cc);
            if (bVar3) {
              Fixed_Copy(auStack_68,&local_20->nDistance);
            }
            else {
              local_dc = FixedSubtract(&local_74->nZ,&local_5c->nZ);
              local_d8 = FixedMultiply(&local_78,&local_dc);
              local_d4 = FixedAdd(&local_5c->nZ,&local_d8);
              Fixed_Copy(auStack_68,&local_d4);
            }
          }
          iVar1 = local_54 * 3;
          local_54 = local_54 + 1;
          FixedVec3_Copy(local_58 + iVar1,&uStack_70);
        }
      }
    }
    local_1c->nCount = local_54;
    if (local_1c->pPoints != (Vec3 *)0x0) {
      if (local_1c->pPoints != (Vec3 *)0x0) {
        operator_delete_array(local_1c->pPoints);
      }
      local_1c->pPoints = (Vec3 *)0x0;
    }
    CopyMemory(local_1c->pPoints,local_58,local_54 * 0xc);
    if (local_3c != (undefined4 *)0x0) {
      if (local_3c != (undefined4 *)0x0) {
        operator_delete_array(local_3c);
      }
      local_3c = (undefined4 *)0x0;
    }
    if (local_40 != (undefined4 *)0x0) {
      if (local_40 != (undefined4 *)0x0) {
        operator_delete_array(local_40);
      }
      local_40 = (undefined4 *)0x0;
    }
    if ((local_58 != (undefined4 *)0x0) && (local_58 != (undefined4 *)0x0)) {
      operator_delete_array(local_58);
    }
  }
  return;
}


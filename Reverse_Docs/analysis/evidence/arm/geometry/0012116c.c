// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0012116c
// Existing name: FixedMat4_LookAt
// Exact native signature: Matrix4 * __stdcall FixedMat4_LookAt(Matrix4 * output, Vec3 * position, Vec3 * target, Vec3 * up)
// Body: 0x0012116c..0x001214b7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0004b78c", "name": "AboutDlg_PrepareModelRenderer"}, {"address": "000fc8c0", "name": "Camera_Ctor"}, {"address": "000fc238", "name": "Camera_CtorDuplicate"}, {"address": "0006dc60", "name": "Camera_SetLookAt"}, {"address": "0005f388", "name": "GameUIDlg_PrepareItemModels"}]
// callees: [{"address": "00011654", "name": "FixedLessEqual"}, {"address": "000116c8", "name": "FixedNegate"}, {"address": "00127ec0", "name": "FixedVec3_Cross"}, {"address": "00127e84", "name": "FixedVec3_Dot"}, {"address": "00127b90", "name": "FixedVec3_Normalize"}, {"address": "00011054", "name": "FixedVec3_Subtract"}, {"address": "00013860", "name": "FixedVec3_Zero"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "0003e5d0", "name": "Fixed_ShiftLeftAssign"}]
// refs: ["0x00008000", "0x00010000", "0x00010d60", "0x00010d98", "0x00011054", "0x00011654", "0x000116c8", "0x00013860", "0x0003e5d0", "0x00121258", "0x00121294", "0x00127b90", "0x00127e84", "0x00127ec0"]


// Camera/positive-Z look-at. forward=normalize(target-position); right=up cross forward. If each
// RAW SIGNED right component <=0x4000 (no absolute value), shift all right components left 8 before
// normalization. Store right/up/forward rows and negative dot(position) translations.
// 
// P12-K01: LookAt normalizes target-position at 0x12118c-0x1211a8. For position==target, zero
// forward/right vectors produce a zero orientation 3x3 (with bottom-right 1); there is no
// prior-direction fallback.

Matrix4 * FixedMat4_LookAt(Matrix4 *output,Vec3 *position,Vec3 *target,Vec3 *up)

{
  bool bVar1;
  bool bVar2;
  undefined4 uStack_88;
  int local_84;
  undefined4 local_80;
  int local_7c;
  undefined4 local_78;
  int local_74;
  undefined4 local_70;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  undefined4 uStack_64;
  Vec3 VStack_60;
  int iStack_4c;
  int iStack_48;
  int iStack_44;
  Vec3 VStack_40;
  Vec3 VStack_30;
  Vec3 *local_20;
  Vec3 *local_1c;
  Vec3 *local_18;
  Matrix4 *local_14;
  
  local_20 = up;
  local_1c = target;
  local_18 = position;
  local_14 = output;
  FixedVec3_Subtract(&VStack_30,target,position);
  FixedVec3_Normalize(&VStack_30,&VStack_30);
  FixedVec3_Zero(&VStack_40.nX);
  FixedVec3_Cross(&VStack_40,local_20,&VStack_30);
  bVar1 = false;
  Fixed_Set(&iStack_44,0x4000);
  bVar2 = FixedLessEqual(&VStack_40.nX,&iStack_44);
  if (bVar2) {
    Fixed_Set(&iStack_48,0x4000);
    bVar2 = FixedLessEqual(&VStack_40.nY,&iStack_48);
    if (bVar2) {
      Fixed_Set(&iStack_4c,0x4000);
      bVar2 = FixedLessEqual(&VStack_40.nZ,&iStack_4c);
      if (bVar2) {
        bVar1 = true;
      }
    }
  }
  if (bVar1) {
    Fixed_ShiftLeftAssign(&VStack_40.nX,8);
    Fixed_ShiftLeftAssign(&VStack_40.nY,8);
    Fixed_ShiftLeftAssign(&VStack_40.nZ,8);
  }
  FixedVec3_Normalize(&VStack_40,&VStack_40);
  FixedVec3_Zero(&VStack_60.nX);
  FixedVec3_Cross(&VStack_60,&VStack_30,&VStack_40);
  Fixed_Copy(local_14->aValues,&VStack_40.nX);
  Fixed_Copy(local_14->aValues + 1,&VStack_60.nX);
  Fixed_Copy(local_14->aValues + 2,&VStack_30.nX);
  Fixed_Set(&uStack_64,0);
  Fixed_Copy(local_14->aValues + 3,&uStack_64);
  Fixed_Copy(local_14->aValues + 4,&VStack_40.nY);
  Fixed_Copy(local_14->aValues + 5,&VStack_60.nY);
  Fixed_Copy(local_14->aValues + 6,&VStack_30.nY);
  Fixed_Set(&uStack_68,0);
  Fixed_Copy(local_14->aValues + 7,&uStack_68);
  Fixed_Copy(local_14->aValues + 8,&VStack_40.nZ);
  Fixed_Copy(local_14->aValues + 9,&VStack_60.nZ);
  Fixed_Copy(local_14->aValues + 10,&VStack_30.nZ);
  Fixed_Set(&uStack_6c,0);
  Fixed_Copy(local_14->aValues + 0xb,&uStack_6c);
  local_74 = FixedVec3_Dot(&VStack_40,local_18);
  local_70 = FixedNegate(&local_74);
  Fixed_Copy(local_14->aValues + 0xc,&local_70);
  local_7c = FixedVec3_Dot(&VStack_60,local_18);
  local_78 = FixedNegate(&local_7c);
  Fixed_Copy(local_14->aValues + 0xd,&local_78);
  local_84 = FixedVec3_Dot(&VStack_30,local_18);
  local_80 = FixedNegate(&local_84);
  Fixed_Copy(local_14->aValues + 0xe,&local_80);
  Fixed_Set(&uStack_88,0x10000);
  Fixed_Copy(local_14->aValues + 0xf,&uStack_88);
  return local_14;
}


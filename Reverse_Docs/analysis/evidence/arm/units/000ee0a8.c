// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000ee0a8
// Existing name: ObjectGroup_UpdateLod
// Exact native signature: void __stdcall ObjectGroup_UpdateLod(ObjectGroup * this)
// Body: 0x000ee0a8..0x000ee18f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000d9c54", "name": "VisUnit_Update"}]
// callees: [{"address": "0001151c", "name": "FixedGreater"}, {"address": "00011230", "name": "FixedShiftRight"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "00075c20", "name": "Fixed_ShiftRightAssign"}, {"address": "000ebfc8", "name": "Object_GetCameraDepth"}]
// refs: ["0x00010d60", "0x00010d98", "0x00011230", "0x0001151c", "0x00075c20", "0x000ebfc8", "0x000ee100", "0x000ee134", "0x000ee164", "0x000ee188"]


// Caches camera depth and halves the LOD threshold while moving toward object zero.

void ObjectGroup_UpdateLod(ObjectGroup *this)

{
  bool bVar1;
  int iStack_20;
  int local_1c;
  int local_18;
  ObjectGroup *local_14;
  
  local_14 = this;
  local_18 = Object_GetCameraDepth(this->aObjects[0]);
  Fixed_Copy(&local_14->cameraDepth,&local_18);
  if (local_14->nCount == 1) {
    local_14->nCurrent = 0;
  }
  else {
    Fixed_Set(&iStack_20,0x8c0000);
    local_1c = FixedShiftRight(&iStack_20,1);
    local_14->nCurrent = local_14->nCount + -1;
    while ((local_14->nCurrent != 0 &&
           (bVar1 = FixedGreater(&local_14->cameraDepth,&local_1c), !bVar1))) {
      local_14->nCurrent = local_14->nCurrent + -1;
      Fixed_ShiftRightAssign(&local_1c,1);
    }
  }
  return;
}


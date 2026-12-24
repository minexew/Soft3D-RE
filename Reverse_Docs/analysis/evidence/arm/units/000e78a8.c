// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e78a8
// Existing name: PhysicUnit_UpdateShadowTransform
// Exact native signature: void __stdcall PhysicUnit_UpdateShadowTransform(PhysicUnit * this, Matrix4 * matrix)
// Body: 0x000e78a8..0x000e7907
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000e6238", "name": "PhysicUnit_UpdateShadow"}]
// callees: [{"address": "000f12f8", "name": "FakeShadow_SetSecondaryTransform"}, {"address": "00022348", "name": "Object_SetSecondaryTransform"}]
// refs: ["0x00022348", "0x000e78e4", "0x000e78f4", "0x000f12f8"]


// Selects object secondary transform or FakeShadow transform and marks it dirty.

void PhysicUnit_UpdateShadowTransform(PhysicUnit *this,Matrix4 *matrix)

{
  if ((this->base_VisUnit).pShadowObject == (Object *)0x0) {
    FakeShadow_SetSecondaryTransform((this->base_VisUnit).pFakeShadow,matrix);
  }
  else {
    Object_SetSecondaryTransform((this->base_VisUnit).pShadowObject,matrix);
  }
  (this->base_VisUnit).bShadowTransformDirty = 1;
  return;
}


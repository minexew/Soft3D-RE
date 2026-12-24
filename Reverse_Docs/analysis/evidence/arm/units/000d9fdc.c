// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000d9fdc
// Existing name: VisUnit_SetDepthBias
// Exact native signature: void __stdcall VisUnit_SetDepthBias(VisUnit * this, Fixed bias)
// Body: 0x000d9fdc..0x000da04f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0006d06c", "name": "GameSI_SetThingDepthBias"}]
// callees: [{"address": "00010ec8", "name": "ObjectGroup_GetObject"}, {"address": "000da4f4", "name": "Object_SetDepthBias"}]
// refs: ["0x00010ec8", "0x000d9ffc", "0x000da038", "0x000da048", "0x000da4f4"]


// SetDepthBias calls Object_SetDepthBias for group slots 0 and 1 exactly (loop index 0 then 1).
// Portable skips absent slots to avoid native out-of-range access.

void VisUnit_SetDepthBias(VisUnit *this,Fixed bias)

{
  Object *pOVar1;
  int local_20;
  
  for (local_20 = 0; local_20 < 1; local_20 = local_20 + 1) {
    pOVar1 = ObjectGroup_GetObject(this->pObjectGroup,local_20);
    if (pOVar1 != (Object *)0x0) {
      Object_SetDepthBias((int)pOVar1,bias);
    }
  }
  return;
}


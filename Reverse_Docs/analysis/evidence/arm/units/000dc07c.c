// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000dc07c
// Existing name: VisUnit_SetLightingEnabled
// Exact native signature: void __stdcall VisUnit_SetLightingEnabled(VisUnit * this, bool enabled)
// Body: 0x000dc07c..0x000dc0f3
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0006d498", "name": "GameSI_SetThingLighting"}]
// callees: [{"address": "00010ec8", "name": "ObjectGroup_GetObject"}, {"address": "00031cfc", "name": "Object_SetLightingEnabled"}]
// refs: ["0x00010ec8", "0x00031cfc", "0x000dc0a0", "0x000dc0dc", "0x000dc0ec"]


// SetLightingEnabled calls Object_SetLightingEnabled for group slots 0 and 1 exactly.
// GameSI_SetThingLighting reaches this helper; portable no longer updates only slot zero.

void VisUnit_SetLightingEnabled(VisUnit *this,bool enabled)

{
  Object *this_00;
  int local_20;
  
  for (local_20 = 0; local_20 < 1; local_20 = local_20 + 1) {
    this_00 = ObjectGroup_GetObject(this->pObjectGroup,local_20);
    if (this_00 != (Object *)0x0) {
      Object_SetLightingEnabled(this_00,enabled);
    }
  }
  return;
}


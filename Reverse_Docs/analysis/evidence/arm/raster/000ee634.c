// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000ee634
// Existing name: Lensflare_Ctor
// Exact native signature: Lensflare * __stdcall Lensflare_Ctor(Lensflare * this)
// Body: 0x000ee634..0x000ee6e3
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0003fce4", "name": "MyGameUnitMgr_Ctor"}, {"address": "00040490", "name": "MyGameUnitMgr_CtorDuplicate"}]
// callees: [{"address": "00013860", "name": "FixedVec3_Zero"}, {"address": "000eea90", "name": "LensflareElement_Ctor"}, {"address": "000ee798", "name": "Lensflare_ClearElements"}, {"address": "00028e24", "name": "Renderable_Ctor"}]
// refs: ["0x00000024<0x00155288", "0x00013860", "0x00028e24", "0x000ee67c", "0x000ee6ac", "0x000ee6e4", "0x000ee798", "0x000eea90", "0x000eebd8<0x0015d288", "0x00155288", "0x0015d288<0x000ee6e4"]


// Construct a Lensflare with a zero source and five disabled elements.

Lensflare * Lensflare_Ctor(Lensflare *this)

{
  int local_24;
  LensflareElement *local_20;
  
  Renderable_Ctor(&this->pVtable);
  this->pVtable = PTR_vtable_Lensflare_functions_000ee6e4;
  FixedVec3_Zero(&(this->source).nX);
  local_20 = this->aElements;
  for (local_24 = 4; local_24 != -1; local_24 = local_24 + -1) {
    LensflareElement_Ctor(local_20);
    local_20 = local_20 + 1;
  }
  Lensflare_ClearElements(this);
  return this;
}


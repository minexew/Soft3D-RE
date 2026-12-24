// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000dbac0
// Existing name: Things_SetAnimationByName
// Exact native signature: int __stdcall Things_SetAnimationByName(Things * this, wchar16 * name, wchar16 * directory)
// Body: 0x000dbac0..0x000dbb6f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000e4e78", "name": "ResManager_GetResource"}]
// refs: ["0x000dbb3c", "0x000dbb64", "0x000e4e78"]


// Things name-based main animation. Null name bypasses resource lookup. Null/missing resource is
// passed to virtual SetAnimation with direction=1, loop=1; helper returns zero regardless. It does
// not preserve the previous animation on failure.

int Things_SetAnimationByName(Things *this,wchar16 *name,wchar16 *directory)

{
  void *pvVar1;
  
  if (name == (wchar16 *)0x0) {
    (**(code **)((int)(this->base_PhysicUnit).base_VisUnit.base_GameUnit.base_MsgReceiverInterface.
                      pVtable + 0x38))(this,0,1,1);
  }
  else {
    pvVar1 = ResManager_GetResource
                       ((this->base_PhysicUnit).base_VisUnit.pResourceManager,2,
                        (this->base_PhysicUnit).base_VisUnit.nCacheLevel,name,directory);
    (**(code **)((int)(this->base_PhysicUnit).base_VisUnit.base_GameUnit.base_MsgReceiverInterface.
                      pVtable + 0x38))(this,pvVar1,1,1);
  }
  return 0;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000db5e0
// Existing name: Things_Ctor
// Exact native signature: Things * __stdcall Things_Ctor(Things * this, s3dResManager * resources, int cacheLevel, Renderer * renderer, AudioManager * audio, Bsp * bsp)
// Body: 0x000db5e0..0x000db693
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000825dc", "name": "Breakable_Ctor"}, {"address": "0003f8d0", "name": "Pickable_Ctor"}, {"address": "0003f824", "name": "Pickable_CtorDuplicate"}, {"address": "00032338", "name": "Pushable_Ctor"}, {"address": "00032298", "name": "Pushable_CtorDuplicate"}]
// callees: [{"address": "000e5f10", "name": "PhysicUnit_Ctor"}]
// refs: ["0x00000008<0x00153f80", "0x000db694", "0x000db814<0x0015bf80", "0x000e5f10", "0x00153f80", "0x0015bf80<0x000db694"]


// Sets placed=true, empty alternate resources, flags 0x1e0, and unit type 4.

Things * Things_Ctor(Things *this,s3dResManager *resources,int cacheLevel,Renderer *renderer,
                    AudioManager *audio,Bsp *bsp)

{
  PhysicUnit_Ctor(&this->base_PhysicUnit,resources,cacheLevel,renderer,audio,bsp);
  (this->base_PhysicUnit).base_VisUnit.base_GameUnit.base_MsgReceiverInterface.pVtable =
       PTR_vtable_Things_functions_000db694;
  this->nPlacedOnGround = 1;
  this->nDestroying = 0;
  this->pAlternateObject = (Object *)0x0;
  this->pAlternateAnimation = (Animation *)0x0;
  this->pCurrentLeaf = (BspLeaf *)0x0;
  (this->base_PhysicUnit).dwPhysicsFlags = 0x1e0;
  (this->base_PhysicUnit).base_VisUnit.base_GameUnit.nUnitType = 4;
  return this;
}


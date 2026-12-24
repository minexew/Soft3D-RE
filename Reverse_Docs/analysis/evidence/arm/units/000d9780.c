// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000d9780
// Existing name: VisUnit_SetAnimation
// Exact native signature: void __stdcall VisUnit_SetAnimation(VisUnit * this, Animation * animation, int direction, char loop)
// Body: 0x000d9780..0x000d98bf
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000e7848", "name": "PhysicUnit_SetAnimation"}]
// callees: [{"address": "0002205c", "name": "ObjectBounds_Copy"}, {"address": "00010ec8", "name": "ObjectGroup_GetObject"}, {"address": "000ea05c", "name": "Object_SetAnimation"}, {"address": "0001dbe8", "name": "Object_SetAnimationPlayback"}, {"address": "00037058", "name": "VisUnit_SetAnimationPaused"}]
// refs: ["0x00010ec8", "0x0001dbe8", "0x0002205c", "0x00037058", "0x000d97b4", "0x000d9814", "0x000d9824", "0x000d987c", "0x000ea05c"]


// SetAnimation applies resource and optional playback to all group objects and enabled shadow
// object, refreshes local bounds from object zero, clears completion, then calls
// VisUnit_SetAnimationPaused(this,0). No SetAnimationTime(0) call exists.

void VisUnit_SetAnimation(VisUnit *this,Animation *animation,int direction,char loop)

{
  Object *pOVar1;
  int local_24;
  
  this->pAnimation = animation;
  for (local_24 = 0; local_24 < this->pObjectGroup->nCount; local_24 = local_24 + 1) {
    pOVar1 = ObjectGroup_GetObject(this->pObjectGroup,local_24);
    Object_SetAnimation(pOVar1,this->pAnimation);
    if (this->pAnimation != (Animation *)0x0) {
      pOVar1 = ObjectGroup_GetObject(this->pObjectGroup,local_24);
      Object_SetAnimationPlayback(pOVar1,direction,(int)loop);
    }
  }
  if (((this->bShadowEnabled != 0) && (this->pShadowObject != (Object *)0x0)) &&
     (Object_SetAnimation(this->pShadowObject,this->pAnimation),
     this->pAnimation != (Animation *)0x0)) {
    Object_SetAnimationPlayback(this->pShadowObject,direction,(int)loop);
  }
  pOVar1 = ObjectGroup_GetObject(this->pObjectGroup,0);
  ObjectBounds_Copy((undefined4 *)&(this->base_GameUnit).localBounds,
                    (undefined4 *)&pOVar1->primaryBounds);
  this->nAnimationFinished = 0;
                    // Calls the group animation-pause helper with zero; no animation-time write
                    // follows.
  VisUnit_SetAnimationPaused(this,0);
  return;
}


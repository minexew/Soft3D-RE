// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000263b8
// Existing name: VisUnit_SaveState
// Exact native signature: void __stdcall VisUnit_SaveState(VisUnit * this, OutputStream * stream)
// Body: 0x000263b8..0x0002674f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000759fc", "name": "Enemy_SaveState"}, {"address": "0003d4f4", "name": "Player_SaveState"}, {"address": "0003261c", "name": "Things_SaveState"}]
// callees: [{"address": "000267a0", "name": "GameUnit_SaveState"}, {"address": "00010ec8", "name": "ObjectGroup_GetObject"}, {"address": "00118d18", "name": "OutputStream_WriteBool"}, {"address": "00118de8", "name": "OutputStream_WriteByte"}, {"address": "001191e8", "name": "OutputStream_WriteFixedBE"}, {"address": "00118fcc", "name": "OutputStream_WriteInt32BE"}, {"address": "00119400", "name": "OutputStream_WriteVec3BE"}, {"address": "00119150", "name": "OutputStream_WriteWideString"}, {"address": "00026750", "name": "Resource_GetDirectory"}, {"address": "00026778", "name": "Resource_GetName"}]
// refs: ["0x00010ec8", "0x00026464", "0x00026644", "0x00026650", "0x000266b8", "0x000266c4", "0x0002671c", "0x00026728", "0x00026750", "0x00026778", "0x000267a0", "0x00118d18", "0x00118de8", "0x00118fcc", "0x00119150", "0x001191e8", "0x00119400"]


// Serialize GameUnit state, cache level, object resources, and per-object
// axes/render/animation/material state. The four native flag bytes are frustum-culled +0x68,
// lighting-enabled +0x69, ambient-only +0x6a, and external-transform +0x6b. Shadow resources,
// animation, completion, and positional audio follow.

void VisUnit_SaveState(VisUnit *this,OutputStream *stream)

{
  Object *pOVar1;
  wchar16 *pwVar2;
  int local_20;
  
  GameUnit_SaveState(&this->base_GameUnit,stream);
  OutputStream_WriteInt32BE(stream,this->nCacheLevel);
  if (this->pObjectGroup == (ObjectGroup *)0x0) {
    OutputStream_WriteInt32BE(stream,0);
  }
  else {
    OutputStream_WriteInt32BE(stream,this->pObjectGroup->nCount);
    pOVar1 = ObjectGroup_GetObject(this->pObjectGroup,0);
    pwVar2 = (wchar16 *)Resource_GetName((int)pOVar1->pModel);
    OutputStream_WriteWideString(stream,pwVar2);
    pwVar2 = (wchar16 *)Resource_GetDirectory((int)pOVar1->pModel);
    OutputStream_WriteWideString(stream,pwVar2);
    for (local_20 = 0; local_20 < this->pObjectGroup->nCount; local_20 = local_20 + 1) {
      pOVar1 = ObjectGroup_GetObject(this->pObjectGroup,local_20);
      OutputStream_WriteVec3BE(stream,&pOVar1->axisZ);
      OutputStream_WriteVec3BE(stream,&pOVar1->axisX);
      OutputStream_WriteVec3BE(stream,&pOVar1->axisY);
      OutputStream_WriteFixedBE(stream,pOVar1->nDepthBias);
      OutputStream_WriteFixedBE(stream,pOVar1->nObjectIntensity);
      OutputStream_WriteInt32BE(stream,pOVar1->nRenderMode);
      OutputStream_WriteByte(stream,pOVar1->bFrustumCulled);
      OutputStream_WriteByte(stream,pOVar1->bLightingEnabled);
      OutputStream_WriteByte(stream,pOVar1->bAmbientLightOnly);
      OutputStream_WriteByte(stream,pOVar1->bExternalTransformEnabled);
      OutputStream_WriteInt32BE(stream,pOVar1->nAnimationPaused);
      OutputStream_WriteInt32BE(stream,pOVar1->nAnimationTime);
      OutputStream_WriteInt32BE(stream,pOVar1->nAnimationDirection);
      OutputStream_WriteInt32BE(stream,pOVar1->nLoopAnimation);
      OutputStream_WriteInt32BE(stream,pOVar1->nAnimationSpeed);
      OutputStream_WriteFixedBE(stream,pOVar1->pMaterials->nMinimumIntensity);
      OutputStream_WriteFixedBE(stream,pOVar1->pMaterials->nMaximumIntensity);
      OutputStream_WriteFixedBE(stream,pOVar1->pMaterials->nIntensity);
      OutputStream_WriteFixedBE(stream,pOVar1->pMaterials->nIntensitySpeed);
    }
  }
  OutputStream_WriteBool(stream,this->bShadowEnabled);
  OutputStream_WriteBool(stream,this->bShadowTransformDirty);
  if (this->pShadowObject == (Object *)0x0) {
    OutputStream_WriteByte(stream,0);
  }
  else {
    OutputStream_WriteByte(stream,1);
    pwVar2 = (wchar16 *)Resource_GetName((int)this->pShadowObject->pModel);
    OutputStream_WriteWideString(stream,pwVar2);
  }
  if (this->pAnimation == (Animation *)0x0) {
    OutputStream_WriteByte(stream,0);
  }
  else {
    OutputStream_WriteByte(stream,1);
    pwVar2 = (wchar16 *)Resource_GetName((int)this->pAnimation);
    OutputStream_WriteWideString(stream,pwVar2);
    pwVar2 = (wchar16 *)Resource_GetDirectory((int)this->pAnimation);
    OutputStream_WriteWideString(stream,pwVar2);
  }
  OutputStream_WriteInt32BE(stream,this->nAnimationFinished);
  OutputStream_WriteInt32BE(stream,this->nPositionalAudio);
  return;
}


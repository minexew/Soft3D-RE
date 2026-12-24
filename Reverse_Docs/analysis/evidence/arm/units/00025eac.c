// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00025eac
// Existing name: VisUnit_LoadState
// Exact native signature: void __stdcall VisUnit_LoadState(VisUnit * this, InputStream * stream)
// Body: 0x00025eac..0x00026333
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00075a68", "name": "Enemy_LoadState"}, {"address": "0003d278", "name": "Player_LoadState"}, {"address": "0003276c", "name": "Things_LoadState"}]
// callees: [{"address": "00026334", "name": "GameUnit_LoadState"}, {"address": "00117c44", "name": "InputStream_ReadBool"}, {"address": "00117cd8", "name": "InputStream_ReadByte"}, {"address": "0011800c", "name": "InputStream_ReadFixedBE"}, {"address": "00117e18", "name": "InputStream_ReadInt32BE"}, {"address": "00118190", "name": "InputStream_ReadVec3BE"}, {"address": "00117f18", "name": "InputStream_ReadWideString"}, {"address": "00010ec8", "name": "ObjectGroup_GetObject"}, {"address": "000d94b8", "name": "VisUnit_LoadAlternateObject"}, {"address": "000d9374", "name": "VisUnit_LoadObjects"}]
// refs: ["0x00010ec8", "0x00025f88", "0x00026184", "0x00026204", "0x00026294", "0x00026304", "0x00026334", "0x000d9374", "0x000d94b8", "0x00117c44", "0x00117cd8", "0x00117e18", "0x00117f18", "0x0011800c", "0x00118190"]


// Reload visual resources and state. After loading the shared animation, every group object
// receives the final object playback record. ARM passes text pointers to the SetAnimation slot;
// portable code safely resolves the named Animation resource instead.

void VisUnit_LoadState(VisUnit *this,InputStream *stream)

{
  wchar16 *directory;
  byte local_43d;
  int local_43c;
  int local_438;
  int local_434;
  int local_430;
  int local_42c;
  int local_428;
  int local_424;
  wchar16 awStack_420 [256];
  wchar16 awStack_220 [258];
  Object *local_1c;
  InputStream *local_18;
  VisUnit *local_14;
  
  local_18 = stream;
  local_14 = this;
  GameUnit_LoadState(&this->base_GameUnit,stream);
  local_424 = 0;
  InputStream_ReadInt32BE(local_18,&local_14->nCacheLevel);
  InputStream_ReadInt32BE(local_18,&local_424);
  if (local_424 != 0) {
    InputStream_ReadWideString(local_18,awStack_220,0x100);
    InputStream_ReadWideString(local_18,awStack_420,0x100);
    VisUnit_LoadObjects(local_14,awStack_220,awStack_420,local_424);
    (**(code **)((int)(local_14->base_GameUnit).base_MsgReceiverInterface.pVtable + 0x34))
              (local_14,awStack_420);
    for (local_43c = 0; local_43c < local_424; local_43c = local_43c + 1) {
      local_1c = ObjectGroup_GetObject(local_14->pObjectGroup,local_43c);
      InputStream_ReadVec3BE(local_18,&local_1c->axisZ);
      InputStream_ReadVec3BE(local_18,&local_1c->axisX);
      InputStream_ReadVec3BE(local_18,&local_1c->axisY);
      InputStream_ReadFixedBE(local_18,&local_1c->nDepthBias);
      InputStream_ReadFixedBE(local_18,&local_1c->nObjectIntensity);
      InputStream_ReadInt32BE(local_18,&local_1c->nRenderMode);
      InputStream_ReadByte(local_18,&local_1c->bFrustumCulled);
      InputStream_ReadByte(local_18,&local_1c->bLightingEnabled);
      InputStream_ReadByte(local_18,&local_1c->bAmbientLightOnly);
      InputStream_ReadByte(local_18,&local_1c->bExternalTransformEnabled);
      InputStream_ReadInt32BE(local_18,&local_1c->nAnimationPaused);
      InputStream_ReadInt32BE(local_18,&local_1c->nAnimationTime);
      InputStream_ReadInt32BE(local_18,&local_1c->nAnimationDirection);
      InputStream_ReadInt32BE(local_18,&local_1c->nLoopAnimation);
      InputStream_ReadInt32BE(local_18,&local_1c->nAnimationSpeed);
      local_428 = local_1c->nAnimationPaused;
      local_42c = local_1c->nAnimationTime;
      local_430 = local_1c->nAnimationDirection;
      local_434 = local_1c->nLoopAnimation;
      local_438 = local_1c->nAnimationSpeed;
      InputStream_ReadFixedBE(local_18,&local_1c->pMaterials->nMinimumIntensity);
      InputStream_ReadFixedBE(local_18,&local_1c->pMaterials->nMaximumIntensity);
      InputStream_ReadFixedBE(local_18,&local_1c->pMaterials->nIntensity);
      InputStream_ReadFixedBE(local_18,&local_1c->pMaterials->nIntensitySpeed);
    }
  }
  InputStream_ReadBool(local_18,(bool *)&local_14->bShadowEnabled);
  InputStream_ReadBool(local_18,(bool *)&local_14->bShadowTransformDirty);
  local_43d = 0;
  InputStream_ReadByte(local_18,&local_43d);
  if (local_43d != 0) {
    directory = (wchar16 *)&LAB_00000100;
    InputStream_ReadWideString(local_18,awStack_220,0x100);
    VisUnit_LoadAlternateObject(local_14,awStack_220,directory);
  }
  InputStream_ReadByte(local_18,&local_43d);
  if (local_43d != 0) {
    InputStream_ReadWideString(local_18,awStack_220,0x100);
    InputStream_ReadWideString(local_18,awStack_420,0x100);
    (**(code **)((int)(local_14->base_GameUnit).base_MsgReceiverInterface.pVtable + 0x30))
              (local_14,awStack_220,awStack_420);
    for (local_43c = 0; local_43c < local_424; local_43c = local_43c + 1) {
      local_1c = ObjectGroup_GetObject(local_14->pObjectGroup,local_43c);
      local_1c->nAnimationPaused = local_428;
      local_1c->nAnimationTime = local_42c;
      local_1c->nAnimationDirection = local_430;
      local_1c->nLoopAnimation = local_434;
      local_1c->nAnimationSpeed = local_438;
    }
  }
  InputStream_ReadInt32BE(local_18,&local_14->nAnimationFinished);
  InputStream_ReadInt32BE(local_18,&local_14->nPositionalAudio);
  return;
}


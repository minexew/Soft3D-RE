// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000ef53c
// Existing name: GameUnitManager_Ctor
// Exact native signature: GameUnitManager * __stdcall GameUnitManager_Ctor(GameUnitManager * this, s3dResManager * resources, Renderer * renderer, Bsp * bsp, AudioManager * audio, void * gameContext, void * sceneContext)
// Body: 0x000ef53c..0x000ef6cb
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0003fce4", "name": "MyGameUnitMgr_Ctor"}, {"address": "00040490", "name": "MyGameUnitMgr_CtorDuplicate"}]
// callees: [{"address": "000ef8dc", "name": "GameUnitManager_ResetBuckets"}, {"address": "0000f258", "name": "S3dBase_Ctor"}, {"address": "0000f21c", "name": "S3dIO_Ctor"}, {"address": "0000f1b4", "name": "S3dLog_Ctor"}, {"address": "000e47e8", "name": "S3dTimer_Ctor"}]
// refs: ["0x0000001a<0x00155498", "0x0000f1b4", "0x0000f21c", "0x0000f258", "0x000e47e8", "0x000ef5e4", "0x000ef640", "0x000ef6cc", "0x000ef8dc", "0x000f04e4<0x0015d498", "0x00155498", "0x0015d498<0x000ef6cc"]


// Initializes eight empty buckets and six host context pointers.

GameUnitManager *
GameUnitManager_Ctor
          (GameUnitManager *this,s3dResManager *resources,Renderer *renderer,Bsp *bsp,
          AudioManager *audio,void *gameContext,void *sceneContext)

{
  uint bucket;
  
  S3dBase_Ctor(&this->base_s3dBase);
  (this->base_s3dBase).vtable = PTR_vtable_GameUnitManager_functions_000ef6cc;
  S3dTimer_Ctor((s3dTimer *)(this->aEmbedded + 4));
  S3dIO_Ctor((s3dIO *)(this->aEmbedded + 0x10));
  S3dLog_Ctor((s3dLog *)(this->aEmbedded + 0x1c));
  this->pResources = resources;
  this->pRenderer = renderer;
  this->pBsp = bsp;
  this->pAudio = audio;
  this->pGameContext = gameContext;
  this->pSceneContext = sceneContext;
  for (bucket = 0; bucket < 8; bucket = bucket + 1) {
    this->aBuckets[bucket].nCount = 0;
    this->aBuckets[bucket].pFirst = (GameUnit *)0x0;
  }
  GameUnitManager_ResetBuckets(this);
  return this;
}


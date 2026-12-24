// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e39e0
// Existing name: InkShader_StartInk
// Exact native signature: void __stdcall InkShader_StartInk(InkShader * shader, Engine * engine, int reserved, uint * initialHistory, int mode)
// Body: 0x000e39e0..0x000e3a7f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0002e634", "name": "Scene_PostUpdate"}]
// callees: [{"address": "000f308c", "name": "Engine_SetPrepareEnabled"}, {"address": "000f305c", "name": "Engine_SetSubmitEnabled"}]
// refs: ["0x000e3a78", "0x000f305c", "0x000f308c"]


// Start Ink only while inactive and engine nonnull. reserved ignored. initialHistory null means
// first Render uses current. Disables submit and prepare hooks.

void InkShader_StartInk(InkShader *shader,Engine *engine,int reserved,uint *initialHistory,int mode)

{
  if ((engine != (Engine *)0x0) && (shader->nActive == 0)) {
    shader->nCompleted = 0;
    shader->pEngine = engine;
    shader->nMode = mode;
    shader->pPreviousDestination = initialHistory;
    Engine_SetSubmitEnabled(shader->pEngine,0);
    Engine_SetPrepareEnabled(shader->pEngine,0);
    shader->nActive = 1;
  }
  return;
}


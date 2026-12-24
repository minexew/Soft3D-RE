// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00031dc4
// Existing name: Raster_SelectShader
// Exact native signature: void __stdcall Raster_SelectShader(Raster * this, BasicShader * shader)
// Body: 0x00031dc4..0x00031e97
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000c98c8", "name": "Raster_Ctor"}, {"address": "000c9558", "name": "Raster_CtorDuplicate"}, {"address": "00031d8c", "name": "Renderer_SelectShader"}]
// callees: [{"address": "000aec50", "name": "BasicShader_SetEnabled"}]
// refs: ["0x00031e00", "0x00031e4c", "0x00031e5c", "0x00031e6c", "0x000aec50"]


void Raster_SelectShader(Raster *this,BasicShader *shader)

{
  FogShader *local_24;
  
  if (shader == (BasicShader *)0x0) {
    if (this->aRemainingState[0x3c3] == '\0') {
      local_24 = (FogShader *)this->pBasicShader;
    }
    else {
      local_24 = this->pFogShader;
    }
    this->pActiveShader = &local_24->base;
  }
  else {
    this->pActiveShader = shader;
  }
  BasicShader_SetEnabled((int)this->pActiveShader,this->nShaderEnabled);
  return;
}


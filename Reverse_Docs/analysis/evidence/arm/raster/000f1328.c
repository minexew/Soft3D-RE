// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000f1328
// Existing name: FakeShadow_Render
// Exact native signature: void __stdcall FakeShadow_Render(FakeShadow * this)
// Body: 0x000f1328..0x000f14bb
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "00010d98", "name": "Fixed_Set"}, {"address": "0011ac98", "name": "Matrix4_Multiply"}, {"address": "000b106c", "name": "Renderer_DrawSequential"}, {"address": "0003e1b0", "name": "Renderer_SetCullMode"}, {"address": "000ec8b4", "name": "Renderer_SetDepthBias"}, {"address": "000ec7e8", "name": "Renderer_SetDepthWriteEnabled"}, {"address": "000ec6fc", "name": "Renderer_SetFlatColor"}, {"address": "00031b98", "name": "Renderer_SetLightingEnabled"}, {"address": "000ec6b8", "name": "Renderer_SetMatrixPalette"}, {"address": "0003e16c", "name": "Renderer_SetModelMatrix"}, {"address": "0003e344", "name": "Renderer_SetTexture"}, {"address": "0003e140", "name": "Renderer_SetVertexBuffer"}, {"address": "0013a21c", "name": "memcpy"}]
// refs: ["0x00010d98", "0x00031b98", "0x0003e140", "0x0003e16c", "0x0003e1b0", "0x0003e344", "0x000b106c", "0x000ec6b8", "0x000ec6fc", "0x000ec7e8", "0x000ec8b4", "0x0011ac98", "0x0013a21c"]


// Draw the twelve-vertex fan as ten unlit triangles with depth writes off and depth bias 0x12c0000,
// then restore renderer state.

void FakeShadow_Render(FakeShadow *this)

{
  FakeShadow *pFVar1;
  int local_68;
  int local_64;
  Matrix4 local_60;
  FakeShadow *local_1c;
  
  local_1c = this;
  Matrix4_Multiply(&local_60,(Matrix4 *)((this->transform).aValues + 1),
                   (Matrix4 *)((this->secondaryTransform).aValues + 1));
  Renderer_SetModelMatrix(local_1c->pRenderer,&local_60);
  Renderer_SetLightingEnabled((int)local_1c->pRenderer,0);
  Renderer_SetDepthWriteEnabled(local_1c->pRenderer,'\0');
  Fixed_Set(&local_64,0x12c0000);
  Renderer_SetDepthBias(local_1c->pRenderer,local_64);
  Renderer_SetTexture((int)local_1c->pRenderer,(void *)0x0);
  pFVar1 = local_1c;
  memcpy(&local_60,(void *)((int)&local_1c[1].pVtable + 2),2);
  Renderer_SetFlatColor(pFVar1->pRenderer,(ushort)local_60.aValues[0]);
  Renderer_SetCullMode(local_1c->pRenderer,0);
  Renderer_SetMatrixPalette((int)local_1c->pRenderer,0,0);
  Renderer_SetVertexBuffer(local_1c->pRenderer,(SojVertices *)&(local_1c->vertices).dwStrideWords);
  Renderer_DrawSequential(local_1c->pRenderer,6,0,10);
  Renderer_SetCullMode(local_1c->pRenderer,2);
  Fixed_Set(&local_68,0);
  Renderer_SetDepthBias(local_1c->pRenderer,local_68);
  Renderer_SetDepthWriteEnabled(local_1c->pRenderer,'\x01');
  Renderer_SetLightingEnabled((int)local_1c->pRenderer,1);
  return;
}


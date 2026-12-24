// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x001120d0
// Existing name: BillboardGroup_Ctor
// Exact native signature: BillboardGroup * __stdcall BillboardGroup_Ctor(BillboardGroup * this, int capacity)
// Body: 0x001120d0..0x0011231b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000a7578", "name": "AllocateMemory"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "00010d98", "name": "Fixed_Set"}, {"address": "000a764c", "name": "FreeMemory"}, {"address": "00028e24", "name": "Renderable_Ctor"}, {"address": "000d78c0", "name": "SojVertices_Parse"}, {"address": "0003e104", "name": "VertexBuffer_Ctor"}, {"address": "0003e0c0", "name": "VertexBuffer_GetVertex"}, {"address": "00139f4c", "name": "operator_new_array"}]
// refs: ["0x00010d60", "0x00010d98", "0x00028e24", "0x0003e0c0", "0x0003e104", "0x000a7578", "0x000a764c", "0x000d78c0", "0x001121ac", "0x0011231c", "0x00112dcc<0x0015f6d0", "0x00139f4c", "0x001576d0", "0x0015f6d0<0x0011231c"]


// Allocate the billboard pointer array and one four-vertex position+UV quad; count starts at zero.

BillboardGroup * BillboardGroup_Ctor(BillboardGroup *this,int capacity)

{
  BillboardGroup *pBVar1;
  void *pvVar2;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 *local_2c;
  undefined4 *local_28;
  undefined4 *local_24;
  int local_20;
  BillboardGroup *local_1c;
  
  local_20 = capacity;
  local_1c = this;
  Renderable_Ctor(&this->pVtable);
  local_1c->pVtable = PTR_vtable_BillboardGroup_functions_0011231c;
  *(undefined2 *)((int)&local_1c->ppBillboards + 2) = 0;
  local_1c->dwBlendMode = 0;
  VertexBuffer_Ctor((SojVertices *)&(local_1c->vertices).dwStrideWords);
  local_28 = AllocateMemory(0x60);
  *local_28 = 5;
  local_28[1] = 0x14;
  local_28[2] = 4;
  local_28[3] = 0x50;
  local_24 = local_28;
  SojVertices_Parse((SojVertices *)&(local_1c->vertices).dwStrideWords,&local_24);
  if (local_28 != (undefined4 *)0x0) {
    FreeMemory(local_28);
    local_28 = (undefined4 *)0x0;
  }
  pvVar2 = VertexBuffer_GetVertex((SojVertices *)&(local_1c->vertices).dwStrideWords,0);
  local_2c = (undefined4 *)((int)pvVar2 + 8);
  Fixed_Set(&uStack_30,0);
  Fixed_Copy(local_2c,&uStack_30);
  pvVar2 = VertexBuffer_GetVertex((SojVertices *)&(local_1c->vertices).dwStrideWords,1);
  local_2c = (undefined4 *)((int)pvVar2 + 8);
  Fixed_Set(&uStack_34,0);
  Fixed_Copy(local_2c,&uStack_34);
  pvVar2 = VertexBuffer_GetVertex((SojVertices *)&(local_1c->vertices).dwStrideWords,2);
  local_2c = (undefined4 *)((int)pvVar2 + 8);
  Fixed_Set(&uStack_38,0);
  Fixed_Copy(local_2c,&uStack_38);
  pvVar2 = VertexBuffer_GetVertex((SojVertices *)&(local_1c->vertices).dwStrideWords,3);
  local_2c = (undefined4 *)((int)pvVar2 + 8);
  Fixed_Set(&uStack_3c,0);
  Fixed_Copy(local_2c,&uStack_3c);
  pBVar1 = local_1c;
  pvVar2 = operator_new_array(local_20 << 2);
  pBVar1->pTexture = pvVar2;
  *(short *)&local_1c->ppBillboards = (short)local_20;
  (local_1c->vertices).dwFormat = 0;
  return local_1c;
}


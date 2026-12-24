// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000f0624
// Existing name: FakeShadow_Ctor
// Exact native signature: FakeShadow * __stdcall FakeShadow_Ctor(FakeShadow * this)
// Body: 0x000f0624..0x000f06e3
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0008c37c", "name": "BullyDay3_Spawn"}, {"address": "00023d8c", "name": "BullyDay5_Spawn"}, {"address": "000167b0", "name": "Lord_Spawn"}, {"address": "000419b0", "name": "MyGameUnitMgr_InitializeEnemyPools"}, {"address": "000d968c", "name": "VisUnit_EnableShadow"}]
// callees: [{"address": "00031020", "name": "Color565_Ctor"}, {"address": "0011b110", "name": "Matrix4_Identity"}, {"address": "00050ec8", "name": "Matrix4_Zero"}, {"address": "00061d0c", "name": "PackRgb565Void"}, {"address": "00028e24", "name": "Renderable_Ctor"}, {"address": "0003e104", "name": "VertexBuffer_Ctor"}]
// refs: ["0x00028e24", "0x00031020", "0x0003e104", "0x00050ec8", "0x00061d0c", "0x000f06e4", "0x000f14bc<0x0015d5d8", "0x0011b110", "0x001555d8", "0x0015d5d8<0x000f06e4"]


// Construct empty geometry, identity transforms, and black color.

FakeShadow * FakeShadow_Ctor(FakeShadow *this)

{
  Renderable_Ctor(&this->pVtable);
  this->pVtable = PTR_vtable_FakeShadow_functions_000f06e4;
  VertexBuffer_Ctor((SojVertices *)&(this->vertices).dwStrideWords);
  Matrix4_Zero((this->transform).aValues + 1);
  Matrix4_Zero((this->secondaryTransform).aValues + 1);
  Color565_Ctor((undefined1 *)((int)&this[1].pVtable + 2));
  Matrix4_Identity((this->transform).aValues + 1);
  PackRgb565Void((uint8_t *)((int)&this[1].pVtable + 2),0,0,0);
  return this;
}


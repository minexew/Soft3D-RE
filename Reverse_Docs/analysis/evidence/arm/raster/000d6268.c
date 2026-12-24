// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000d6268
// Existing name: Renderer_ClipPolygonAndRasterize
// Exact native signature: undefined __stdcall Renderer_ClipPolygonAndRasterize(undefined4 * param_1, undefined2 * param_2, undefined2 * param_3, undefined2 * param_4)
// Body: 0x000d6268..0x000d73f7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000b2d54", "name": "Renderer_ClipAndRasterizeTriangle"}]
// callees: [{"address": "000b58ec", "name": "FixedToInt"}, {"address": "000d74c0", "name": "FixedVec2_Copy"}, {"address": "00010d60", "name": "Fixed_Copy"}, {"address": "000cba40", "name": "Raster_PrepareClippedPolygon"}, {"address": "000ca278", "name": "Raster_PreparePolygon"}, {"address": "000ca29c", "name": "Raster_PrepareTriangle"}, {"address": "000b4a6c", "name": "Renderer_CheckTriangleWinding"}, {"address": "000d5504", "name": "Renderer_ClipPolygonEdge"}, {"address": "000d73f8", "name": "Renderer_CopyClipVertex"}]
// refs: ["0x00000000<0x0015babc<0x0015bac4<0x0015bacc<0x0015bad4<0x0015badc", "0x00010d60", "0x000b4a6c", "0x000b58ec", "0x000ca278", "0x000ca29c", "0x000cba40", "0x000d5504", "0x000d59ac<0x0015bac0", "0x000d5b0c<0x0015bac8", "0x000d5c6c<0x0015bad8", "0x000d5dcc<0x0015bad0", "0x000d5f2c<0x0015bab8", "0x000d635c", "0x000d6390", "0x000d63c0", "0x000d6418", "0x000d643c", "0x000d6540", "0x000d6548", "0x000d662c", "0x000d6650", "0x000d6738", "0x000d675c", "0x000d6844", "0x000d6868", "0x000d6950", "0x000d6974", "0x000d6988", "0x000d70c0", "0x000d70c4", "0x000d70c8", "0x000d70cc", "0x000d70d0", "0x000d70d4", "0x000d70f4", "0x000d73e4", "0x000d73f0", "0x000d73f8", "0x000d74c0", "0x00153ab8", "0x00153abc", "0x00153ac0", "0x00153ac4", "0x00153ac8", "0x00153acc", "0x00153ad0", "0x00153ad4", "0x00153ad8", "0x00153adc", "0x0015bab8<0x000d70c0", "0x0015babc", "0x0015bac0<0x000d70c4", "0x0015bac4", "0x0015bac8<0x000d70c8", "0x0015bacc", "0x0015bad0<0x000d70cc", "0x0015bad4", "0x0015bad8<0x000d70d0", "0x0015badc", "0xffffffd8<0x00153ad8", "0xffffffdf<0x00153abc"]


// Clip the triangle through near and screen planes and rasterize it. Near clipping is followed by
// one winding check on the first three resulting vertices. Screen clipping preserves that
// accepted/rejected decision; subsequent fan triangles are rendered without another culling
// decision. An original triangle uses the polygon path, while a near-clipped polygon with more than
// three vertices is triangulated as a fan.

void Renderer_ClipPolygonAndRasterize
               (undefined4 *param_1,undefined2 *param_2,undefined2 *param_3,undefined2 *param_4)

{
  short sVar1;
  ushort uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  ushort local_2c;
  short local_2a;
  
  Renderer_CopyClipVertex((undefined2 *)(param_1 + 0xd),param_2);
  Renderer_CopyClipVertex((undefined2 *)(param_1 + 0x1a),param_3);
  Renderer_CopyClipVertex((undefined2 *)(param_1 + 0x27),param_4);
  local_2c = *(ushort *)((int)param_1 + 0x36) | *(ushort *)((int)param_1 + 0x6a) |
             *(ushort *)((int)param_1 + 0x9e);
  if ((local_2c >> 4 & 1) == 0) {
    *(undefined2 *)((int)param_1 + 0x376) = 0;
    *(undefined2 *)(param_1 + 0xdd) = 3;
  }
  else {
    uVar2 = Renderer_ClipPolygonEdge
                      (param_1,(int)(param_1 + 0xd),(int)(param_1 + 0x75),0x10,3,
                       *(void **)PTR_PTR_000d70c0,*(uint *)(PTR_PTR_000d70c0 + 4));
    *(ushort *)(param_1 + 0xdd) = uVar2;
    if (*(ushort *)(param_1 + 0xdd) < 3) {
      return;
    }
    uVar3 = Renderer_CheckTriangleWinding
                      ((Renderer *)*param_1,(RendererClipVertex *)(param_1 + 0x75),
                       (RendererClipVertex *)(param_1 + 0x82),(RendererClipVertex *)(param_1 + 0x8f)
                      );
    if (uVar3 != 0) {
      return;
    }
    *(undefined2 *)((int)param_1 + 0x376) = 1;
    local_2c = 0;
    local_2a = *(short *)(param_1 + 0xdd);
    while (local_2a = local_2a + -1, local_2a != -1) {
      local_2c = local_2c | *(ushort *)((int)param_1 + local_2a * 0x34 + 0x1d6);
    }
  }
  sVar1 = *(short *)(param_1 + 0xdd);
  if (sVar1 == 3) {
    Renderer_CopyClipVertex
              ((undefined2 *)(param_1[1] + 0x54),
               (undefined2 *)(param_1 + (uint)*(ushort *)((int)param_1 + 0x376) * 0x68 + 0xd));
    Renderer_CopyClipVertex
              ((undefined2 *)(param_1[1] + 0x88),
               (undefined2 *)(param_1 + (uint)*(ushort *)((int)param_1 + 0x376) * 0x68 + 0x1a));
    Renderer_CopyClipVertex
              ((undefined2 *)(param_1[1] + 0xbc),
               (undefined2 *)(param_1 + (uint)*(ushort *)((int)param_1 + 0x376) * 0x68 + 0x27));
    Raster_PreparePolygon(param_1[1]);
  }
  if ((local_2c & 1) != 0) {
    uVar2 = Renderer_ClipPolygonEdge
                      (param_1,(int)(param_1 + (uint)*(ushort *)((int)param_1 + 0x376) * 0x68 + 0xd)
                       ,(int)(param_1 + (*(ushort *)((int)param_1 + 0x376) ^ 1) * 0x68 + 0xd),1,
                       *(ushort *)(param_1 + 0xdd),*(void **)PTR_PTR_000d70c4,
                       *(uint *)(PTR_PTR_000d70c4 + 4));
    *(ushort *)(param_1 + 0xdd) = uVar2;
    if (*(ushort *)(param_1 + 0xdd) < 3) {
      return;
    }
    *(ushort *)((int)param_1 + 0x376) = *(ushort *)((int)param_1 + 0x376) ^ 1;
  }
  if ((local_2c >> 1 & 1) != 0) {
    uVar2 = Renderer_ClipPolygonEdge
                      (param_1,(int)(param_1 + (uint)*(ushort *)((int)param_1 + 0x376) * 0x68 + 0xd)
                       ,(int)(param_1 + (*(ushort *)((int)param_1 + 0x376) ^ 1) * 0x68 + 0xd),2,
                       *(ushort *)(param_1 + 0xdd),*(void **)PTR_PTR_000d70c8,
                       *(uint *)(PTR_PTR_000d70c8 + 4));
    *(ushort *)(param_1 + 0xdd) = uVar2;
    if (*(ushort *)(param_1 + 0xdd) < 3) {
      return;
    }
    *(ushort *)((int)param_1 + 0x376) = *(ushort *)((int)param_1 + 0x376) ^ 1;
  }
  if ((local_2c >> 3 & 1) != 0) {
    uVar2 = Renderer_ClipPolygonEdge
                      (param_1,(int)(param_1 + (uint)*(ushort *)((int)param_1 + 0x376) * 0x68 + 0xd)
                       ,(int)(param_1 + (*(ushort *)((int)param_1 + 0x376) ^ 1) * 0x68 + 0xd),8,
                       *(ushort *)(param_1 + 0xdd),*(void **)PTR_PTR_000d70cc,
                       *(uint *)(PTR_PTR_000d70cc + 4));
    *(ushort *)(param_1 + 0xdd) = uVar2;
    if (*(ushort *)(param_1 + 0xdd) < 3) {
      return;
    }
    *(ushort *)((int)param_1 + 0x376) = *(ushort *)((int)param_1 + 0x376) ^ 1;
  }
  if ((local_2c >> 2 & 1) != 0) {
    uVar2 = Renderer_ClipPolygonEdge
                      (param_1,(int)(param_1 + (uint)*(ushort *)((int)param_1 + 0x376) * 0x68 + 0xd)
                       ,(int)(param_1 + (*(ushort *)((int)param_1 + 0x376) ^ 1) * 0x68 + 0xd),4,
                       *(ushort *)(param_1 + 0xdd),*(void **)PTR_PTR_000d70d0,
                       *(uint *)(PTR_PTR_000d70d0 + 4));
    *(ushort *)(param_1 + 0xdd) = uVar2;
    if (*(ushort *)(param_1 + 0xdd) < 3) {
      return;
    }
    *(ushort *)((int)param_1 + 0x376) = *(ushort *)((int)param_1 + 0x376) ^ 1;
  }
  if (sVar1 == 3) {
    *(uint *)(param_1[1] + 0x50) = (uint)*(ushort *)(param_1 + 0xdd);
    for (local_2a = 0; (int)local_2a < (int)(uint)*(ushort *)(param_1 + 0xdd);
        local_2a = local_2a + 1) {
      *(undefined4 *)(local_2a * 0x34 + param_1[1] + 0x68) =
           param_1[(uint)*(ushort *)((int)param_1 + 0x376) * 0x68 + local_2a * 0xd + 0x12];
      *(undefined4 *)(local_2a * 0x34 + param_1[1] + 0x6c) =
           param_1[(uint)*(ushort *)((int)param_1 + 0x376) * 0x68 + local_2a * 0xd + 0x13];
      FixedVec2_Copy((undefined4 *)(local_2a * 0x34 + param_1[1] + 0x7c),
                     param_1 + (uint)*(ushort *)((int)param_1 + 0x376) * 0x68 +
                               local_2a * 0xd + 0x17);
      Fixed_Copy((undefined4 *)(local_2a * 0x34 + param_1[1] + 0x60),
                 param_1 + (uint)*(ushort *)((int)param_1 + 0x376) * 0x68 + local_2a * 0xd + 0x10);
      Fixed_Copy((undefined4 *)(local_2a * 0x34 + param_1[1] + 0x84),
                 param_1 + (uint)*(ushort *)((int)param_1 + 0x376) * 0x68 + local_2a * 0xd + 0x19);
    }
    Raster_PrepareClippedPolygon(param_1[1]);
  }
  else {
    for (local_2a = 1; (int)local_2a < (int)(*(ushort *)(param_1 + 0xdd) - 1);
        local_2a = local_2a + 1) {
      *(undefined4 *)(param_1[1] + 8) =
           param_1[(uint)*(ushort *)((int)param_1 + 0x376) * 0x68 + 0x12];
      *(undefined4 *)(param_1[1] + 0xc) =
           param_1[(uint)*(ushort *)((int)param_1 + 0x376) * 0x68 + 0x13];
      *(undefined4 *)(param_1[1] + 0x10) =
           param_1[(uint)*(ushort *)((int)param_1 + 0x376) * 0x68 + 0x10];
      *(undefined4 *)(param_1[1] + 0x14) =
           param_1[(uint)*(ushort *)((int)param_1 + 0x376) * 0x68 + 0x17];
      *(undefined4 *)(param_1[1] + 0x18) =
           param_1[(uint)*(ushort *)((int)param_1 + 0x376) * 0x68 + 0x18];
      iVar5 = param_1[1];
      iVar4 = FixedToInt(param_1 + (uint)*(ushort *)((int)param_1 + 0x376) * 0x68 + 0x19);
      *(int *)(iVar5 + 0x1c) = iVar4;
      *(undefined4 *)(param_1[1] + 0x20) =
           param_1[(uint)*(ushort *)((int)param_1 + 0x376) * 0x68 + local_2a * 0xd + 0x12];
      *(undefined4 *)(param_1[1] + 0x24) =
           param_1[(uint)*(ushort *)((int)param_1 + 0x376) * 0x68 + local_2a * 0xd + 0x13];
      *(undefined4 *)(param_1[1] + 0x28) =
           param_1[(uint)*(ushort *)((int)param_1 + 0x376) * 0x68 + local_2a * 0xd + 0x10];
      *(undefined4 *)(param_1[1] + 0x2c) =
           param_1[(uint)*(ushort *)((int)param_1 + 0x376) * 0x68 + local_2a * 0xd + 0x17];
      *(undefined4 *)(param_1[1] + 0x30) =
           param_1[(uint)*(ushort *)((int)param_1 + 0x376) * 0x68 + local_2a * 0xd + 0x18];
      iVar5 = param_1[1];
      iVar4 = FixedToInt(param_1 + (uint)*(ushort *)((int)param_1 + 0x376) * 0x68 +
                                   local_2a * 0xd + 0x19);
      *(int *)(iVar5 + 0x34) = iVar4;
      *(undefined4 *)(param_1[1] + 0x38) =
           param_1[(uint)*(ushort *)((int)param_1 + 0x376) * 0x68 + local_2a * 0xd + 0x1f];
      *(undefined4 *)(param_1[1] + 0x3c) =
           param_1[(uint)*(ushort *)((int)param_1 + 0x376) * 0x68 + local_2a * 0xd + 0x20];
      *(undefined4 *)(param_1[1] + 0x40) =
           param_1[(uint)*(ushort *)((int)param_1 + 0x376) * 0x68 + local_2a * 0xd + 0x1d];
      *(undefined4 *)(param_1[1] + 0x44) =
           param_1[(uint)*(ushort *)((int)param_1 + 0x376) * 0x68 + local_2a * 0xd + 0x24];
      *(undefined4 *)(param_1[1] + 0x48) =
           param_1[(uint)*(ushort *)((int)param_1 + 0x376) * 0x68 + local_2a * 0xd + 0x25];
      iVar5 = param_1[1];
      iVar4 = FixedToInt(param_1 + local_2a * 0xd +
                                   (uint)*(ushort *)((int)param_1 + 0x376) * 0x68 + 0x26);
      *(int *)(iVar5 + 0x4c) = iVar4;
      Raster_PrepareTriangle((Raster *)param_1[1],'\x01');
    }
  }
  return;
}


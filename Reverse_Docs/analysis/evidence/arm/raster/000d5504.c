// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000d5504
// Existing name: Renderer_ClipPolygonEdge
// Exact native signature: ushort __stdcall Renderer_ClipPolygonEdge(void * clipper, int input, int output, ushort planeMask, ushort count, void * callback, uint descriptorFlags)
// Body: 0x000d5504..0x000d59ab
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000d6268", "name": "Renderer_ClipPolygonAndRasterize"}]
// callees: [{"address": "000d73f8", "name": "Renderer_CopyClipVertex"}]
// refs: ["0x000d5540", "0x000d55d4", "0x000d5608", "0x000d562c", "0x000d576c", "0x000d57f8", "0x000d5884", "0x000d5910", "0x000d591c", "0x000d5984", "0x000d599c", "0x000d73f8"]


ushort Renderer_ClipPolygonEdge
                 (void *clipper,int input,int output,ushort planeMask,ushort count,void *callback,
                 uint descriptorFlags)

{
  ushort uVar1;
  ushort uVar2;
  code *local_2c;
  ushort local_24;
  ushort local_22;
  ushort local_20;
  
  local_22 = count - 1;
  local_24 = 0;
  for (local_20 = 0; local_20 < count; local_20 = local_20 + 1) {
    uVar1 = *(ushort *)((uint)local_22 * 0x34 + input + 2) & planeMask;
    uVar2 = *(ushort *)((uint)local_20 * 0x34 + input + 2) & planeMask;
    if ((uVar2 == 0) || (uVar1 == 0)) {
      if (uVar1 != uVar2) {
        if (((descriptorFlags ^ 1) & 1) == 0) {
          local_2c = *(code **)((int)callback + *(int *)(((int)descriptorFlags >> 1) + (int)clipper)
                               );
        }
        else {
          local_2c = callback;
        }
        (*local_2c)(((int)descriptorFlags >> 1) + (int)clipper,(uint)local_22 * 0x34 + input,
                    (uint)local_20 * 0x34 + input,(uint)local_24 * 0x34 + output);
        *(undefined2 *)((uint)local_24 * 0x34 + output + 2) = 0;
        if (*(int *)((uint)local_24 * 0x34 + output + 0x14) < *(int *)((int)clipper + 8)) {
          *(ushort *)((uint)local_24 * 0x34 + output + 2) =
               *(ushort *)((uint)local_24 * 0x34 + output + 2) | 1;
        }
        if (*(int *)((uint)local_24 * 0x34 + output + 0x18) < *(int *)((int)clipper + 0x10)) {
          *(ushort *)((uint)local_24 * 0x34 + output + 2) =
               *(ushort *)((uint)local_24 * 0x34 + output + 2) | 4;
        }
        if (*(int *)((int)clipper + 0xc) < *(int *)((uint)local_24 * 0x34 + output + 0x14)) {
          *(ushort *)((uint)local_24 * 0x34 + output + 2) =
               *(ushort *)((uint)local_24 * 0x34 + output + 2) | 2;
        }
        if (*(int *)((int)clipper + 0x14) < *(int *)((uint)local_24 * 0x34 + output + 0x18)) {
          *(ushort *)((uint)local_24 * 0x34 + output + 2) =
               *(ushort *)((uint)local_24 * 0x34 + output + 2) | 8;
        }
        local_24 = local_24 + 1;
      }
      if (uVar2 == 0) {
        Renderer_CopyClipVertex
                  ((undefined2 *)((uint)local_24 * 0x34 + output),
                   (undefined2 *)((uint)local_20 * 0x34 + input));
        local_24 = local_24 + 1;
      }
    }
    local_22 = local_20;
  }
  return local_24;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e829c
// Existing name: ParseSojModel
// Exact native signature: int __stdcall ParseSojModel(void * this, void * data)
// Body: 0x000e829c..0x000e8bd3
// Revision: {"decompiled": true, "epoch": "5169d957", "modification_number": 3, "saved_time": 1797165507590, "token": "1797165507590:5169d957:3", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000e8198", "name": "LoadSojResource"}]
// callees: [{"address": "00010d60", "name": "Fixed_Copy"}, {"address": "000ed184", "name": "IdentityValueB"}, {"address": "0000f298", "name": "NullLog"}, {"address": "000ed0f8", "name": "SojMaterial_Ctor"}, {"address": "000ed990", "name": "SojMaterial_Parse"}, {"address": "000e8c94", "name": "SojSurface_Ctor"}, {"address": "000ecf44", "name": "SojSurface_Parse"}, {"address": "000e8bd8", "name": "VertexBuffer_Clear"}, {"address": "0013a08c", "name": "operator_delete_array"}, {"address": "00139f4c", "name": "operator_new_array"}]
// refs: ["0x0000f298", "0x00010d60", "0x000e8310", "0x000e833c", "0x000e834c", "0x000e8358", "0x000e83ac", "0x000e83d8", "0x000e83e8", "0x000e83f4", "0x000e84c4", "0x000e859c", "0x000e85a4", "0x000e85b8", "0x000e866c", "0x000e8698", "0x000e86a8", "0x000e86b4", "0x000e8708", "0x000e8734", "0x000e8744", "0x000e8750", "0x000e875c", "0x000e876c", "0x000e8868", "0x000e8934", "0x000e893c", "0x000e8950", "0x000e89a0", "0x000e8adc", "0x000e8b08", "0x000e8b18", "0x000e8b24", "0x000e8b78", "0x000e8ba4", "0x000e8bb4", "0x000e8bc0", "0x000e8bd4", "0x000e8bd8", "0x000e8c94", "0x000ecf44", "0x000ed0f8", "0x000ed184", "0x000ed990", "0x00139f4c", "0x0013a08c", "0x00154ae8", "0x0015cae8<0x000e8bd4", "0xffffffd8"]


// Verified SOJ top-level parser and ownership.
// Parses material records, surface records and six bounds words. Material errors return 6; surface
// parser statuses are ignored. Zero surfaces frees both arrays after bounds and returns success.
// Serialized stream cursors advance byteSize&~3.

int ParseSojModel(void *this,void *data)

{
  void *pvVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  int local_a0;
  int local_9c;
  int local_90;
  undefined4 *local_8c;
  undefined4 *local_80;
  int local_70;
  int local_6c;
  int local_5c;
  SojMaterial *local_58;
  undefined4 *local_4c;
  int local_3c;
  int local_38;
  uint local_30;
  uint local_24;
  undefined4 *local_20;
  void *local_1c;
  
  local_20 = data;
  local_1c = this;
  if (*(int *)((int)this + 0x130) != 0) {
    if (*(int *)((int)this + 0x130) != 0) {
      local_38 = *(int *)(*(int *)((int)this + 0x130) + -4) * 0x34 + *(int *)((int)this + 0x130);
      while (*(int *)((int)local_1c + 0x130) != local_38) {
        local_38 = local_38 + -0x34;
        IdentityValueB(local_38);
      }
      operator_delete_array((void *)(*(int *)((int)local_1c + 0x130) + -8));
    }
    *(undefined4 *)((int)local_1c + 0x130) = 0;
  }
  if (*(int *)((int)local_1c + 0x140) != 0) {
    if (*(int *)((int)local_1c + 0x140) != 0) {
      local_3c = *(int *)(*(int *)((int)local_1c + 0x140) + -4) * 0x30 +
                 *(int *)((int)local_1c + 0x140);
      while (*(int *)((int)local_1c + 0x140) != local_3c) {
        local_3c = local_3c + -0x30;
        VertexBuffer_Clear(local_3c);
      }
      operator_delete_array((void *)(*(int *)((int)local_1c + 0x140) + -8));
    }
    *(undefined4 *)((int)local_1c + 0x140) = 0;
  }
  pvVar1 = local_1c;
  uVar4 = *local_20;
  local_20 = local_20 + 1;
  *(undefined4 *)((int)local_1c + 300) = uVar4;
  if (*(int *)((int)local_1c + 300) != 0) {
    local_5c = *(int *)((int)local_1c + 300);
    puVar2 = operator_new_array(local_5c * 0x34 + 8);
    local_4c = puVar2;
    if (puVar2 != (undefined4 *)0x0) {
      local_4c = puVar2 + 2;
      *puVar2 = 0x34;
      puVar2[1] = local_5c;
      local_58 = (SojMaterial *)local_4c;
      while (local_5c = local_5c + -1, local_5c != -1) {
        SojMaterial_Ctor(local_58);
        local_58 = local_58 + 1;
      }
    }
    *(undefined4 **)((int)pvVar1 + 0x130) = local_4c;
    for (local_24 = 0; local_24 < *(uint *)((int)local_1c + 300); local_24 = local_24 + 1) {
      iVar3 = SojMaterial_Parse((SojMaterial *)(local_24 * 0x34 + *(int *)((int)local_1c + 0x130)),
                                &local_20);
      if (iVar3 != 0) {
        NullLog((wchar16 *)PTR_u_Object_LoadFromMemory__failed_1_000e8bd4);
        if (*(int *)((int)local_1c + 0x130) != 0) {
          if (*(int *)((int)local_1c + 0x130) != 0) {
            local_6c = *(int *)(*(int *)((int)local_1c + 0x130) + -4) * 0x34 +
                       *(int *)((int)local_1c + 0x130);
            while (*(int *)((int)local_1c + 0x130) != local_6c) {
              local_6c = local_6c + -0x34;
              IdentityValueB(local_6c);
            }
            operator_delete_array((void *)(*(int *)((int)local_1c + 0x130) + -8));
          }
          *(undefined4 *)((int)local_1c + 0x130) = 0;
        }
        if (*(int *)((int)local_1c + 0x140) != 0) {
          if (*(int *)((int)local_1c + 0x140) != 0) {
            local_70 = *(int *)(*(int *)((int)local_1c + 0x140) + -4) * 0x30 +
                       *(int *)((int)local_1c + 0x140);
            while (*(int *)((int)local_1c + 0x140) != local_70) {
              local_70 = local_70 + -0x30;
              VertexBuffer_Clear(local_70);
            }
            operator_delete_array((void *)(*(int *)((int)local_1c + 0x140) + -8));
          }
          *(undefined4 *)((int)local_1c + 0x140) = 0;
        }
        return 6;
      }
    }
  }
  pvVar1 = local_1c;
  *(undefined4 *)((int)local_1c + 0x134) = *local_20;
  puVar2 = local_20 + 2;
  *(undefined4 *)((int)local_1c + 0x138) = local_20[1];
  local_20 = local_20 + 3;
  *(undefined4 *)((int)local_1c + 0x13c) = *puVar2;
  if (*(int *)((int)local_1c + 0x134) != 0) {
    local_90 = *(int *)((int)local_1c + 0x134);
    puVar2 = operator_new_array(local_90 * 0x30 + 8);
    local_80 = puVar2;
    if (puVar2 != (undefined4 *)0x0) {
      local_80 = puVar2 + 2;
      *puVar2 = 0x30;
      puVar2[1] = local_90;
      local_8c = local_80;
      while (local_90 = local_90 + -1, local_90 != -1) {
        SojSurface_Ctor(local_8c);
        local_8c = local_8c + 0xc;
      }
    }
    *(undefined4 **)((int)pvVar1 + 0x140) = local_80;
    for (local_30 = 0; local_30 < *(uint *)((int)local_1c + 0x134); local_30 = local_30 + 1) {
      SojSurface_Parse((SojSurface *)(local_30 * 0x30 + *(int *)((int)local_1c + 0x140)),&local_20);
    }
  }
  puVar2 = local_20;
  puVar5 = local_20 + 1;
  Fixed_Copy((undefined4 *)((int)local_1c + 0x144),local_20);
  Fixed_Copy((undefined4 *)((int)local_1c + 0x148),puVar5);
  Fixed_Copy((undefined4 *)((int)local_1c + 0x14c),puVar2 + 2);
  Fixed_Copy((undefined4 *)((int)local_1c + 0x150),puVar2 + 3);
  Fixed_Copy((undefined4 *)((int)local_1c + 0x154),puVar2 + 4);
  puVar5 = puVar2 + 6;
  Fixed_Copy((undefined4 *)((int)local_1c + 0x158),puVar2 + 5);
  if (*(int *)((int)local_1c + 0x134) == 0) {
    local_20 = puVar5;
    if (*(int *)((int)local_1c + 0x130) != 0) {
      if (*(int *)((int)local_1c + 0x130) != 0) {
        local_9c = *(int *)(*(int *)((int)local_1c + 0x130) + -4) * 0x34 +
                   *(int *)((int)local_1c + 0x130);
        while (*(int *)((int)local_1c + 0x130) != local_9c) {
          local_9c = local_9c + -0x34;
          IdentityValueB(local_9c);
        }
        operator_delete_array((void *)(*(int *)((int)local_1c + 0x130) + -8));
      }
      *(undefined4 *)((int)local_1c + 0x130) = 0;
    }
    if (*(int *)((int)local_1c + 0x140) != 0) {
      if (*(int *)((int)local_1c + 0x140) != 0) {
        local_a0 = *(int *)(*(int *)((int)local_1c + 0x140) + -4) * 0x30 +
                   *(int *)((int)local_1c + 0x140);
        while (*(int *)((int)local_1c + 0x140) != local_a0) {
          local_a0 = local_a0 + -0x30;
          VertexBuffer_Clear(local_a0);
        }
        operator_delete_array((void *)(*(int *)((int)local_1c + 0x140) + -8));
      }
      *(undefined4 *)((int)local_1c + 0x140) = 0;
    }
  }
  return 0;
}


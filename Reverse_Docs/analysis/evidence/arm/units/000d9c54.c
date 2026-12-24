// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000d9c54
// Existing name: VisUnit_Update
// Exact native signature: void __stdcall VisUnit_Update(undefined this)
// Body: 0x000d9c54..0x000d9db7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00022c04", "name": "ElectricSaw_Update"}, {"address": "000e64b8", "name": "PhysicUnit_Update"}]
// callees: [{"address": "000f12c8", "name": "FakeShadow_SetTransform"}, {"address": "00010f08", "name": "FixedVec3_Copy"}, {"address": "000da484", "name": "ObjectGroup_GetCurrentObject"}, {"address": "00010ec8", "name": "ObjectGroup_GetObject"}, {"address": "000ee0a8", "name": "ObjectGroup_UpdateLod"}, {"address": "000ee190", "name": "ObjectGroup_UpdateTransforms"}, {"address": "00022320", "name": "Object_GetModelMatrix"}, {"address": "00022154", "name": "Object_SetModelMatrix"}, {"address": "000da444", "name": "VisUnit_SetSoundPosition"}]
// refs: ["0x00010ec8", "0x00010f08", "0x00022154", "0x00022320", "0x000d9d30", "0x000d9d58", "0x000d9db0", "0x000da444", "0x000da484", "0x000ee0a8", "0x000ee190", "0x000f12c8"]


// Visual update: object-zero position, shared group transform/bounds, depth and LOD, primary
// pointer, enabled shadow, then sound position. Sound update requires soundInstance, listIndex!=-1
// and nonnull audio manager.

void VisUnit_Update(int param_1)

{
  Object *pOVar1;
  Matrix4 *pMVar2;
  
  if (*(int *)(param_1 + 0x54) != 0) {
    pOVar1 = ObjectGroup_GetObject(*(ObjectGroup **)(param_1 + 0x54),0);
    FixedVec3_Copy(&(pOVar1->position).nX,(undefined4 *)(param_1 + 0xc));
    ObjectGroup_UpdateTransforms(*(ObjectGroup **)(param_1 + 0x54));
    ObjectGroup_UpdateLod(*(ObjectGroup **)(param_1 + 0x54));
    pOVar1 = ObjectGroup_GetCurrentObject(*(ObjectGroup **)(param_1 + 0x54));
    *(Object **)(param_1 + 0x58) = pOVar1;
    if (*(char *)(param_1 + 0x5c) != '\0') {
      if (*(int *)(param_1 + 0x60) == 0) {
        pOVar1 = ObjectGroup_GetObject(*(ObjectGroup **)(param_1 + 0x54),0);
        pMVar2 = Object_GetModelMatrix(pOVar1);
        FakeShadow_SetTransform(*(FakeShadow **)(param_1 + 100),pMVar2);
      }
      else {
        FixedVec3_Copy((undefined4 *)(*(int *)(param_1 + 0x60) + 0x18),(undefined4 *)(param_1 + 0xc)
                      );
        pOVar1 = ObjectGroup_GetObject(*(ObjectGroup **)(param_1 + 0x54),0);
        pMVar2 = Object_GetModelMatrix(pOVar1);
        Object_SetModelMatrix(*(Object **)(param_1 + 0x60),pMVar2);
      }
    }
    if (((*(int *)(param_1 + 0x8c) != 0) && (*(int *)(*(int *)(param_1 + 0x8c) + 0x34) != -1)) &&
       (*(int *)(param_1 + 0x84) != 0)) {
      VisUnit_SetSoundPosition
                (*(int *)(param_1 + 0x80),*(int *)(*(int *)(param_1 + 0x8c) + 0x34),
                 (void *)(param_1 + 0xc));
    }
  }
  return;
}


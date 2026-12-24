// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000d9db8
// Existing name: VisUnit_SubmitRenderables
// Exact native signature: void __stdcall VisUnit_SubmitRenderables(undefined this, RenderQueues * queues)
// Body: 0x000d9db8..0x000d9ee7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00075800", "name": "Enemy_SubmitRenderables"}, {"address": "0003b7b4", "name": "Player_SubmitRenderables"}, {"address": "00032990", "name": "Things_SubmitRenderables"}]
// callees: [{"address": "000da4c4", "name": "ObjectGroup_GetCameraDepth"}, {"address": "00028ea4", "name": "ObjectGroup_GetCameraDepth"}, {"address": "0001e110", "name": "Object_UpdateFrustumVisibility"}, {"address": "0001e044", "name": "RenderQueues_Submit"}]
// refs: ["0x0001e044", "0x0001e110", "0x00028ea4", "0x000d9e04", "0x000d9e4c", "0x000d9e78", "0x000d9ec0", "0x000d9ed4", "0x000d9ee0", "0x000da4c4"]


// Selects opaque queue 3 or transparent queue 4, signs sort depth accordingly, and submits a dirty
// shadow once.

void VisUnit_SubmitRenderables(int param_1,RenderQueues *param_2)

{
  int iVar1;
  Fixed FVar2;
  
  if ((*(int *)(param_1 + 0x58) != 0) &&
     (Object_UpdateFrustumVisibility(*(Object **)(param_1 + 0x58)),
     *(char *)(*(int *)(param_1 + 0x58) + 0x68) == '\0')) {
    iVar1 = ObjectGroup_GetCameraDepth(*(int *)(param_1 + 0x58));
    if (iVar1 == 0) {
      iVar1 = *(int *)(param_1 + 0x58);
      FVar2 = ObjectGroup_GetCameraDepth(*(ObjectGroup **)(param_1 + 0x54));
      *(Fixed *)(iVar1 + 4) = -FVar2;
      RenderQueues_Submit(param_2,*(Renderable **)(param_1 + 0x58),3);
    }
    else {
      iVar1 = *(int *)(param_1 + 0x58);
      FVar2 = ObjectGroup_GetCameraDepth(*(ObjectGroup **)(param_1 + 0x54));
      *(Fixed *)(iVar1 + 4) = FVar2;
      RenderQueues_Submit(param_2,*(Renderable **)(param_1 + 0x58),4);
    }
    if ((*(char *)(param_1 + 0x5c) != '\0') && (*(char *)(param_1 + 0x5d) != '\0')) {
      if (*(int *)(param_1 + 0x60) == 0) {
        RenderQueues_Submit(param_2,*(Renderable **)(param_1 + 100),2);
      }
      else {
        RenderQueues_Submit(param_2,*(Renderable **)(param_1 + 0x60),2);
      }
      *(undefined1 *)(param_1 + 0x5d) = 0;
    }
  }
  return;
}


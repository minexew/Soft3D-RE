// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00050e4c
// Existing name: Renderer_UpdateViewProjection
// Exact native signature: void __stdcall Renderer_UpdateViewProjection(Renderer * this, Matrix4 * view)
// Body: 0x00050e4c..0x00050ec7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0004b78c", "name": "AboutDlg_PrepareModelRenderer"}, {"address": "000fcf48", "name": "Camera_UpdateRoll"}, {"address": "0005f388", "name": "GameUIDlg_PrepareItemModels"}]
// callees: [{"address": "00022184", "name": "Matrix4_Copy"}, {"address": "0011ac98", "name": "Matrix4_Multiply"}, {"address": "000cf310", "name": "Renderer_BuildClipPlanes"}]
// refs: ["0x00022184", "0x000cf310", "0x0011ac98"]


// Update renderer view-projection state after a camera change. Copy view to Renderer+0x94, multiply
// view by projection at +0xd4 using the original operand order, and store the combined matrix at
// +0x114 before rebuilding clip planes. Object palettes and model-view transforms use this combined
// matrix; Object_GetCameraDepth uses unprojected view at +0x94.

void Renderer_UpdateViewProjection(Renderer *this,Matrix4 *view)

{
  Matrix4 MStack_58;
  Matrix4 *local_18;
  Renderer *local_14;
  
  local_18 = view;
  local_14 = this;
  Matrix4_Copy((Matrix4 *)(this->aState + 0x84),view);
  Matrix4_Multiply(&MStack_58,(Matrix4 *)(local_14->aState + 0x84),
                   (Matrix4 *)(local_14->aState + 0xc4));
  Matrix4_Copy((Matrix4 *)(local_14->aState + 0x104),&MStack_58);
  Renderer_BuildClipPlanes((int *)(local_14->aState + 0x1ac),(int *)(local_14->aState + 0x104));
  return;
}


// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00139ffc
// Existing name: __aeabi_idivmod
// Exact native signature: undefined __aeabi_idivmod(void)
// Body: 0x00139ffc..0x00139fff
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 230, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:230", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0004bbc8", "name": "AboutDlg_Update"}, {"address": "000849f8", "name": "BezierCurve3_BinomialCoefficient"}, {"address": "00083364", "name": "Boss_Update"}, {"address": "00079e38", "name": "CameraController_ConfigureOrbit"}, {"address": "0007cc44", "name": "CameraController_StartPath"}, {"address": "0007ec08", "name": "CameraController_UpdatePath"}, {"address": "000f8e34", "name": "Dialog_GetElementFieldAtTime"}, {"address": "000fac78", "name": "Dialog_RenderElement"}, {"address": "000f9258", "name": "Dialog_SetElementTime"}, {"address": "00074090", "name": "Enemy_UpdateAlertDelay"}, {"address": "00074204", "name": "Enemy_UpdateWaitTimer"}, {"address": "000e34d0", "name": "FadeShader_Render"}, {"address": "000afce8", "name": "Fixed_ReciprocalQuarter"}, {"address": "00060d6c", "name": "GameUIDlg_RenderGunHud"}, {"address": "0005a6cc", "name": "GameUIDlg_RenderQte"}, {"address": "0009a170", "name": "IntPow"}, {"address": "0012ef20", "name": "PointCloud_ClipBothAllocBroken"}, {"address": "0012e56c", "name": "PointCloud_ClipPositiveAllocBroken"}, {"address": "0012dbd4", "name": "PointCloud_ClipPositiveInPlace"}, {"address": "0012d75c", "name": "PointCloud_Optimize"}, {"address": "0012fb18", "name": "PointCloud_Validate"}, {"address": "0002d100", "name": "Scene_Update"}, {"address": "001364c0", "name": "ScriptValue_EvaluateOperation"}]
// callees: []
// refs: ["0x0013a000"]


// Symbian import veneer
// __aeabi_idivmod
// DLL: drtaeabi{000a0000}.dll
// Ordinal: 135
// Mangled: __aeabi_idivmod
// Import cell: 0x0013A000

void __aeabi_idivmod(void)

{
                    // WARNING: Could not recover jumptable at 0x00139ffc. Too many branches
                    // WARNING: Treating indirect jump as call
  (*IMP_aeabi_idivmod)();
  return;
}


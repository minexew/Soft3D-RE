// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000115d0
// Existing name: FixedAbsValue
// Exact native signature: int __stdcall FixedAbsValue(int value)
// Body: 0x000115d0..0x00011607
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "00080978", "name": "CameraController_MoveCamera"}, {"address": "000fa6f0", "name": "Dialog_RenderNumber"}, {"address": "0001158c", "name": "FixedAbsDuplicate"}, {"address": "0005faac", "name": "GameUIDlg_DrawSmallNumber"}, {"address": "0004b2b8", "name": "LoadDlg_DrawSaveNumber"}, {"address": "000e6b78", "name": "PhysicUnit_MoveSlide"}]
// callees: []
// refs: ["0x000115f0"]


// Branchless signed absolute value using sign-mask XOR/subtract. INT32_MIN remains INT32_MIN;
// negative zero does not exist.

int FixedAbsValue(int value)

{
  if (value < 0) {
    value = (value ^ value >> 0x1f) - (value >> 0x1f);
  }
  return value;
}


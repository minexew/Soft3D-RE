// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00061b38
// Existing name: FixedSin
// Exact native signature: int __stdcall FixedSin(short angle)
// Body: 0x00061b38..0x00061b67
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "001284fc", "name": "FixedVec3_RotateEuler"}, {"address": "001281b4", "name": "FixedVec3_RotateX"}, {"address": "001282cc", "name": "FixedVec3_RotateY"}, {"address": "001283e4", "name": "FixedVec3_RotateZ"}, {"address": "00055360", "name": "GameUIDlg_Initialize"}, {"address": "0011f6e0", "name": "Matrix4_RotateAxis"}, {"address": "0011e99c", "name": "Matrix4_RotateEuler"}, {"address": "0011d8d4", "name": "Matrix4_RotateX"}, {"address": "0011de74", "name": "Matrix4_RotateY"}, {"address": "0011e408", "name": "Matrix4_RotateZ"}, {"address": "0011ff7c", "name": "Matrix4_SetRotateAxis"}, {"address": "0011f2a8", "name": "Matrix4_SetRotateEuler"}, {"address": "0011dc28", "name": "Matrix4_SetRotateX"}, {"address": "0011e1bc", "name": "Matrix4_SetRotateY"}, {"address": "0011e750", "name": "Matrix4_SetRotateZ"}, {"address": "0012b320", "name": "Quaternion_FromAxisAngle"}, {"address": "0012bbe0", "name": "Quaternion_FromEuler"}]
// callees: [{"address": "00124e78", "name": "FixedSinLookup"}]
// refs: ["0x00124e78"]


// Sine wrapper with signed-short angle storage; lookup behavior depends only on the low 16 bits.

int FixedSin(short angle)

{
  int iVar1;
  
  iVar1 = FixedSinLookup(angle);
  return iVar1;
}


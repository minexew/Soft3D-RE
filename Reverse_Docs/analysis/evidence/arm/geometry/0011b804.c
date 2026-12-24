// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0011b804
// Existing name: Matrix2x2_Determinant
// Exact native signature: int __stdcall Matrix2x2_Determinant(int a, int b, int c, int d)
// Body: 0x0011b804..0x0011b873
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0011b708", "name": "Matrix3x3_Determinant"}]
// callees: [{"address": "00011158", "name": "FixedMultiply"}, {"address": "00011608", "name": "FixedSubtract"}]
// refs: ["0x00011158", "0x00011608"]


// True four-scalar Matrix2x2 determinant: a*d-b*c using FixedMultiply and wrapped subtraction.

int Matrix2x2_Determinant(int a,int b,int c,int d)

{
  int iVar1;
  int local_34;
  int local_30 [2];
  int local_28;
  int local_24;
  int local_20;
  int local_1c [2];
  
  local_28 = d;
  local_24 = c;
  local_20 = b;
  local_1c[0] = a;
  local_30[0] = FixedMultiply(local_1c,&local_28);
  local_34 = FixedMultiply(&local_20,&local_24);
  iVar1 = FixedSubtract(local_30,&local_34);
  return iVar1;
}


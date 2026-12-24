// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0011b708
// Existing name: Matrix3x3_Determinant
// Exact native signature: int __stdcall Matrix3x3_Determinant(int a, int b, int c, int d, int e, int f, int g, int h, int i)
// Body: 0x0011b708..0x0011b803
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0011b370", "name": "Matrix4_Determinant"}, {"address": "0011be64", "name": "Matrix4_Invert"}]
// callees: [{"address": "000111e4", "name": "FixedAdd"}, {"address": "00011158", "name": "FixedMultiply"}, {"address": "00011608", "name": "FixedSubtract"}, {"address": "0011b804", "name": "Matrix2x2_Determinant"}]
// refs: ["0x00011158", "0x000111e4", "0x00011608", "0x0011b804"]


// Nine-scalar Matrix3x3 determinant (formerly Matrix2x2). Calls the true 2x2 primitive at
// 0x0011b804.

int Matrix3x3_Determinant(int a,int b,int c,int d,int e,int f,int g,int h,int i)

{
  int iVar1;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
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
  local_38 = Matrix2x2_Determinant(e,f,h,i);
  local_34 = FixedMultiply(local_1c,&local_38);
  local_40 = Matrix2x2_Determinant(local_20,local_24,h,i);
  local_3c = FixedMultiply(&local_28,&local_40);
  local_30[0] = FixedSubtract(&local_34,&local_3c);
  local_48 = Matrix2x2_Determinant(local_20,local_24,e,f);
  local_44 = FixedMultiply(&g,&local_48);
  iVar1 = FixedAdd(local_30,&local_44);
  return iVar1;
}


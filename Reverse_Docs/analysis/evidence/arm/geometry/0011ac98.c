// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0011ac98
// Existing name: Matrix4_Multiply
// Exact native signature: Matrix4 * __stdcall Matrix4_Multiply(Matrix4 * output, Matrix4 * left, Matrix4 * right)
// Body: 0x0011ac98..0x0011b10f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0004b78c", "name": "AboutDlg_PrepareModelRenderer"}, {"address": "000f1328", "name": "FakeShadow_Render"}, {"address": "0005f388", "name": "GameUIDlg_PrepareItemModels"}, {"address": "000ebad4", "name": "Object_RenderWireframe"}, {"address": "000ebd88", "name": "Object_UpdateMatrixPalette"}, {"address": "000b5144", "name": "Renderer_PrepareDrawState"}, {"address": "00050e4c", "name": "Renderer_UpdateViewProjection"}, {"address": "000b0454", "name": "Renderer_ctor"}]
// callees: [{"address": "00011348", "name": "Fixed_Zero"}, {"address": "00123f80", "name": "Matrix4_SetValues"}]
// refs: ["0x00011348", "0x00123f80"]


// Matrix4 multiply. output,left,right; each output uses signed 64-bit product accumulation and one
// bits-16..47 extraction, then Matrix4_SetValues stores native index order.

Matrix4 * Matrix4_Multiply(Matrix4 *output,Matrix4 *left,Matrix4 *right)

{
  longlong lVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint local_78;
  uint local_74;
  uint local_70;
  uint local_6c;
  uint local_68;
  uint local_64;
  uint local_60;
  uint local_5c;
  uint local_58;
  uint local_54;
  uint local_50;
  uint local_4c;
  uint local_48;
  uint local_44;
  uint local_40;
  uint local_3c;
  Matrix4 *local_38;
  Matrix4 *local_34;
  
  local_38 = right;
  local_34 = left;
  Fixed_Zero(&local_3c);
  Fixed_Zero(&local_40);
  Fixed_Zero(&local_44);
  Fixed_Zero(&local_48);
  Fixed_Zero(&local_4c);
  Fixed_Zero(&local_50);
  Fixed_Zero(&local_54);
  Fixed_Zero(&local_58);
  Fixed_Zero(&local_5c);
  Fixed_Zero(&local_60);
  Fixed_Zero(&local_64);
  Fixed_Zero(&local_68);
  Fixed_Zero(&local_6c);
  Fixed_Zero(&local_70);
  Fixed_Zero(&local_74);
  Fixed_Zero(&local_78);
  iVar2 = local_34->aValues[0];
  iVar3 = local_34->aValues[1];
  iVar4 = local_34->aValues[2];
  iVar5 = local_34->aValues[3];
  lVar1 = (longlong)local_38->aValues[0xc] * (longlong)iVar5 +
          (longlong)local_38->aValues[8] * (longlong)iVar4 +
          (longlong)local_38->aValues[4] * (longlong)iVar3 +
          (longlong)iVar2 * (longlong)local_38->aValues[0];
  local_3c = (uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10;
  lVar1 = (longlong)local_38->aValues[0xd] * (longlong)iVar5 +
          (longlong)local_38->aValues[9] * (longlong)iVar4 +
          (longlong)local_38->aValues[5] * (longlong)iVar3 +
          (longlong)iVar2 * (longlong)local_38->aValues[1];
  local_40 = (uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10;
  lVar1 = (longlong)local_38->aValues[0xe] * (longlong)iVar5 +
          (longlong)local_38->aValues[10] * (longlong)iVar4 +
          (longlong)local_38->aValues[6] * (longlong)iVar3 +
          (longlong)iVar2 * (longlong)local_38->aValues[2];
  local_44 = (uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10;
  lVar1 = (longlong)local_38->aValues[0xf] * (longlong)iVar5 +
          (longlong)local_38->aValues[0xb] * (longlong)iVar4 +
          (longlong)local_38->aValues[7] * (longlong)iVar3 +
          (longlong)iVar2 * (longlong)local_38->aValues[3];
  local_48 = (uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10;
  iVar2 = local_34->aValues[4];
  iVar3 = local_34->aValues[5];
  iVar4 = local_34->aValues[6];
  iVar5 = local_34->aValues[7];
  lVar1 = (longlong)local_38->aValues[0xc] * (longlong)iVar5 +
          (longlong)local_38->aValues[8] * (longlong)iVar4 +
          (longlong)local_38->aValues[4] * (longlong)iVar3 +
          (longlong)iVar2 * (longlong)local_38->aValues[0];
  local_4c = (uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10;
  lVar1 = (longlong)local_38->aValues[0xd] * (longlong)iVar5 +
          (longlong)local_38->aValues[9] * (longlong)iVar4 +
          (longlong)local_38->aValues[5] * (longlong)iVar3 +
          (longlong)iVar2 * (longlong)local_38->aValues[1];
  local_50 = (uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10;
  lVar1 = (longlong)local_38->aValues[0xe] * (longlong)iVar5 +
          (longlong)local_38->aValues[10] * (longlong)iVar4 +
          (longlong)local_38->aValues[6] * (longlong)iVar3 +
          (longlong)iVar2 * (longlong)local_38->aValues[2];
  local_54 = (uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10;
  lVar1 = (longlong)local_38->aValues[0xf] * (longlong)iVar5 +
          (longlong)local_38->aValues[0xb] * (longlong)iVar4 +
          (longlong)local_38->aValues[7] * (longlong)iVar3 +
          (longlong)iVar2 * (longlong)local_38->aValues[3];
  local_58 = (uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10;
  iVar2 = local_34->aValues[8];
  iVar3 = local_34->aValues[9];
  iVar4 = local_34->aValues[10];
  iVar5 = local_34->aValues[0xb];
  lVar1 = (longlong)local_38->aValues[0xc] * (longlong)iVar5 +
          (longlong)local_38->aValues[8] * (longlong)iVar4 +
          (longlong)local_38->aValues[4] * (longlong)iVar3 +
          (longlong)iVar2 * (longlong)local_38->aValues[0];
  local_5c = (uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10;
  lVar1 = (longlong)local_38->aValues[0xd] * (longlong)iVar5 +
          (longlong)local_38->aValues[9] * (longlong)iVar4 +
          (longlong)local_38->aValues[5] * (longlong)iVar3 +
          (longlong)iVar2 * (longlong)local_38->aValues[1];
  local_60 = (uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10;
  lVar1 = (longlong)local_38->aValues[0xe] * (longlong)iVar5 +
          (longlong)local_38->aValues[10] * (longlong)iVar4 +
          (longlong)local_38->aValues[6] * (longlong)iVar3 +
          (longlong)iVar2 * (longlong)local_38->aValues[2];
  local_64 = (uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10;
  lVar1 = (longlong)local_38->aValues[0xf] * (longlong)iVar5 +
          (longlong)local_38->aValues[0xb] * (longlong)iVar4 +
          (longlong)local_38->aValues[7] * (longlong)iVar3 +
          (longlong)iVar2 * (longlong)local_38->aValues[3];
  local_68 = (uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10;
  iVar2 = local_34->aValues[0xc];
  iVar3 = local_34->aValues[0xd];
  iVar4 = local_34->aValues[0xe];
  iVar5 = local_34->aValues[0xf];
  lVar1 = (longlong)local_38->aValues[0xc] * (longlong)iVar5 +
          (longlong)local_38->aValues[8] * (longlong)iVar4 +
          (longlong)local_38->aValues[4] * (longlong)iVar3 +
          (longlong)iVar2 * (longlong)local_38->aValues[0];
  local_6c = (uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10;
  lVar1 = (longlong)local_38->aValues[0xd] * (longlong)iVar5 +
          (longlong)local_38->aValues[9] * (longlong)iVar4 +
          (longlong)local_38->aValues[5] * (longlong)iVar3 +
          (longlong)iVar2 * (longlong)local_38->aValues[1];
  local_70 = (uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10;
  lVar1 = (longlong)local_38->aValues[0xe] * (longlong)iVar5 +
          (longlong)local_38->aValues[10] * (longlong)iVar4 +
          (longlong)local_38->aValues[6] * (longlong)iVar3 +
          (longlong)iVar2 * (longlong)local_38->aValues[2];
  local_74 = (uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10;
  lVar1 = (longlong)local_38->aValues[0xf] * (longlong)iVar5 +
          (longlong)local_38->aValues[0xb] * (longlong)iVar4 +
          (longlong)local_38->aValues[7] * (longlong)iVar3 +
          (longlong)iVar2 * (longlong)local_38->aValues[3];
  local_78 = (uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10;
  Matrix4_SetValues(output->aValues,local_3c,local_40,local_44,local_48,local_4c,local_50,local_54,
                    local_58,local_5c,local_60,local_64,local_68,local_6c,local_70,local_74,local_78
                   );
  return output;
}


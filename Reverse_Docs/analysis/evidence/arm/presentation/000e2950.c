// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e2950
// Existing name: MotionBlurShader_Render
// Exact native signature: void __stdcall MotionBlurShader_Render(MotionBlurShader * shader, void * source, uint * destination)
// Body: 0x000e2950..0x000e3063
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "00031020", "name": "Color565_Ctor"}, {"address": "000afb88", "name": "Rgb565_GetBlue"}, {"address": "000afbc8", "name": "Rgb565_GetGreen"}, {"address": "000afc14", "name": "Rgb565_GetRed"}]
// refs: ["0x00031020", "0x000afb88", "0x000afbc8", "0x000afc14", "0x000e2a18", "0x000e2a30", "0x000e2a8c", "0x000e2ac4", "0x000e2ad0", "0x000e2b30", "0x000e2b48", "0x000e2c38", "0x000e2c4c", "0x000e2c60", "0x000e2cd4", "0x000e2d0c", "0x000e2d80", "0x000e2d98", "0x000e2df4", "0x000e2e2c", "0x000e2e38", "0x000e2e80", "0x000e2e98", "0x000e2f88", "0x000e2f9c", "0x000e2fb0", "0x000e3024", "0x000e305c"]


// MotionBlur presentation. Reset first copies destination into history. Each output/history channel
// is min(255, current/4 + previous*7/8); source depth is ignored.

void MotionBlurShader_Render(MotionBlurShader *shader,void *source,uint *destination)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  ushort blue;
  ushort green;
  ushort red;
  int local_44;
  int local_40;
  int local_3c;
  ushort local_30 [6];
  uint *output;
  uint *historyOutput;
  uint *local_1c;
  undefined4 *input;
  MotionBlurShader *shaderCopy;
  
  local_1c = destination;
  input = source;
  shaderCopy = shader;
  Color565_Ctor((undefined1 *)local_30);
  if ((shaderCopy->base).nEnabled == 1) {
    iVar3 = (shaderCopy->base).nHeight * (shaderCopy->base).nWidth + 1;
    if (shaderCopy->nResetHistory != 0) {
      output = (uint *)((shaderCopy->base).nHeight * ((shaderCopy->base).nWidth * 4 + -4) +
                       (int)local_1c);
      historyOutput =
           (uint *)((int)shaderCopy->pHistory +
                   (shaderCopy->base).nHeight * ((shaderCopy->base).nWidth * 4 + -4));
      for (local_3c = (shaderCopy->base).nHeight; local_3c != 0; local_3c = local_3c + -1) {
        for (local_40 = (shaderCopy->base).nWidth; local_40 != 0; local_40 = local_40 + -1) {
          *historyOutput = *output;
          output = output + -(shaderCopy->base).nHeight;
          historyOutput = historyOutput + -(shaderCopy->base).nHeight;
        }
        output = output + iVar3;
        historyOutput = historyOutput + iVar3;
      }
      shaderCopy->nResetHistory = 0;
    }
    output = (uint *)((shaderCopy->base).nHeight * ((shaderCopy->base).nWidth * 4 + -4) +
                     (int)local_1c);
    historyOutput =
         (uint *)((int)shaderCopy->pHistory +
                 (shaderCopy->base).nHeight * ((shaderCopy->base).nWidth * 4 + -4));
    for (local_40 = (shaderCopy->base).nHeight; local_40 != 0; local_40 = local_40 + -1) {
      for (local_3c = (shaderCopy->base).nWidth; local_3c != 0; local_3c = local_3c + -1) {
        uVar2 = *input;
        input = input + 1;
        local_30[0] = (ushort)uVar2;
        uVar4 = *historyOutput;
        uVar1 = Rgb565_GetRed((int)local_30);
        red = ((ushort)(uVar1 >> 2) & 0xff) + (short)(((uVar4 & 0xff0000) >> 0x10) * 7 >> 3);
        uVar1 = Rgb565_GetGreen(local_30);
        green = ((ushort)(uVar1 >> 2) & 0xff) + (short)(((uVar4 & 0xff00) >> 8) * 7 >> 3);
        uVar1 = Rgb565_GetBlue((byte *)local_30);
        blue = ((ushort)(uVar1 >> 2) & 0xff) + (short)((uVar4 & 0xff) * 7 >> 3);
        if (0xff < red) {
          red = 0xff;
        }
        if (0xff < green) {
          green = 0xff;
        }
        if (0xff < blue) {
          blue = 0xff;
        }
        *historyOutput = (uint)red << 0x10 | (uint)green << 8 | (uint)blue;
        *output = *historyOutput;
        output = output + -(shaderCopy->base).nHeight;
        historyOutput = historyOutput + -(shaderCopy->base).nHeight;
      }
      output = output + iVar3;
      historyOutput = historyOutput + iVar3;
    }
  }
  else {
    iVar3 = (shaderCopy->base).nHeight * (shaderCopy->base).nWidth + 1;
    if (shaderCopy->nResetHistory != 0) {
      output = local_1c + (shaderCopy->base).nHeight + -1;
      historyOutput = shaderCopy->pHistory + (shaderCopy->base).nHeight + -1;
      for (local_44 = (shaderCopy->base).nHeight; local_44 != 0; local_44 = local_44 + -1) {
        for (local_40 = (shaderCopy->base).nWidth; local_40 != 0; local_40 = local_40 + -1) {
          *historyOutput = *output;
          output = output + (shaderCopy->base).nHeight;
          historyOutput = historyOutput + (shaderCopy->base).nHeight;
        }
        output = output + -iVar3;
        historyOutput = historyOutput + -iVar3;
      }
      shaderCopy->nResetHistory = 0;
    }
    output = local_1c + (shaderCopy->base).nHeight + -1;
    historyOutput = shaderCopy->pHistory + (shaderCopy->base).nHeight + -1;
    for (local_44 = (shaderCopy->base).nHeight; local_44 != 0; local_44 = local_44 + -1) {
      for (local_40 = (shaderCopy->base).nWidth; local_40 != 0; local_40 = local_40 + -1) {
        uVar2 = *input;
        input = input + 1;
        local_30[0] = (ushort)uVar2;
        uVar4 = *historyOutput;
        uVar1 = Rgb565_GetRed((int)local_30);
        blue = ((ushort)(uVar1 >> 2) & 0xff) + (short)(((uVar4 & 0xff0000) >> 0x10) * 7 >> 3);
        uVar1 = Rgb565_GetGreen(local_30);
        green = ((ushort)(uVar1 >> 2) & 0xff) + (short)(((uVar4 & 0xff00) >> 8) * 7 >> 3);
        uVar1 = Rgb565_GetBlue((byte *)local_30);
        red = ((ushort)(uVar1 >> 2) & 0xff) + (short)((uVar4 & 0xff) * 7 >> 3);
        if (0xff < blue) {
          blue = 0xff;
        }
        if (0xff < green) {
          green = 0xff;
        }
        if (0xff < red) {
          red = 0xff;
        }
        *historyOutput = (uint)blue << 0x10 | (uint)green << 8 | (uint)red;
        *output = *historyOutput;
        output = output + (shaderCopy->base).nHeight;
        historyOutput = historyOutput + (shaderCopy->base).nHeight;
      }
      output = output + -iVar3;
      historyOutput = historyOutput + -iVar3;
    }
  }
  return;
}


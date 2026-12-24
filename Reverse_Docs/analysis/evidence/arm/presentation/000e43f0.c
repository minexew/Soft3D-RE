// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e43f0
// Existing name: TwistShader_Render
// Exact native signature: void __stdcall TwistShader_Render(TwistShader * shader, void * source, uint * destination)
// Body: 0x000e43f0..0x000e47e7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000e4990", "name": "TwistShader_ExpandRgb565"}]
// refs: ["0x000e4460", "0x000e44b4", "0x000e44c8", "0x000e4500", "0x000e4528", "0x000e4580", "0x000e45d0", "0x000e4608", "0x000e465c", "0x000e4670", "0x000e46a8", "0x000e46d0", "0x000e4728", "0x000e4778", "0x000e47cc", "0x000e4990"]


// Twist: each row starts at offset+1 and rowStep flips at +/-amplitude; sample X clamped. After
// frame offset+=velocity and velocity flips at +/-amplitude. Defaults 2/0/1.

void TwistShader_Render(TwistShader *shader,void *source,uint *destination)

{
  uint *alternateOutput;
  int sample;
  uint inner;
  uint outer;
  uint local_28;
  int rowStep;
  uint *rowOffset;
  void *input;
  
  input = source;
  if ((shader->base).nEnabled == 1) {
    rowOffset = (uint *)((shader->base).nHeight * ((shader->base).nWidth * 4 + -4) +
                        (int)destination);
    rowStep = shader->nOffset;
    local_28 = 1;
    for (outer = 0; outer < (uint)(shader->base).nHeight; outer = outer + 1) {
      rowStep = rowStep + local_28;
      if ((shader->nAmplitude <= rowStep) || (rowStep <= -shader->nAmplitude)) {
        local_28 = -local_28;
      }
      for (inner = 0; inner < (uint)(shader->base).nWidth; inner = inner + 1) {
        sample = inner + rowStep;
        if (sample < 0) {
          sample = 0;
        }
        if ((shader->base).nWidth + -1 < sample) {
          sample = (shader->base).nWidth + -1;
        }
        TwistShader_ExpandRgb565(rowOffset,(ushort)*(undefined4 *)(sample * 4 + (int)input));
        rowOffset = rowOffset + -(shader->base).nHeight;
      }
      input = (void *)((int)input + (shader->base).nWidth * 4);
      rowOffset = rowOffset + (shader->base).nHeight * (shader->base).nWidth + 1;
    }
  }
  else {
    alternateOutput = destination + (shader->base).nHeight;
    sample = shader->nOffset;
    inner = 1;
    for (outer = 0; alternateOutput = alternateOutput + -1, outer < (uint)(shader->base).nHeight;
        outer = outer + 1) {
      sample = sample + inner;
      if ((shader->nAmplitude <= sample) || (sample <= -shader->nAmplitude)) {
        inner = -inner;
      }
      for (local_28 = 0; local_28 < (uint)(shader->base).nWidth; local_28 = local_28 + 1) {
        rowStep = local_28 + sample;
        if (rowStep < 0) {
          rowStep = 0;
        }
        if ((shader->base).nWidth + -1 < rowStep) {
          rowStep = (shader->base).nWidth + -1;
        }
        TwistShader_ExpandRgb565(alternateOutput,(ushort)*(undefined4 *)(rowStep * 4 + (int)input));
        alternateOutput = alternateOutput + (shader->base).nHeight;
      }
      input = (void *)((int)input + (shader->base).nWidth * 4);
      alternateOutput = alternateOutput + -((shader->base).nHeight * (shader->base).nWidth);
    }
  }
  shader->nOffset = shader->nOffset + shader->nVelocity;
  if ((shader->nAmplitude <= shader->nOffset) || (shader->nOffset <= -shader->nAmplitude)) {
    shader->nVelocity = -shader->nVelocity;
  }
  return;
}


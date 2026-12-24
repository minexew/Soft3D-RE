// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000e3ae4
// Existing name: InkShader_Render
// Exact native signature: void __stdcall InkShader_Render(InkShader * this, void * source, uint * destination)
// Body: 0x000e3ae4..0x000e3e57
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "00031020", "name": "Color565_Ctor"}, {"address": "000f302c", "name": "Engine_SetPostUpdateEnabled"}, {"address": "000f2ffc", "name": "Engine_SetPreUpdateEnabled"}, {"address": "000f308c", "name": "Engine_SetPrepareEnabled"}, {"address": "000f305c", "name": "Engine_SetSubmitEnabled"}, {"address": "000e4824", "name": "InkShader_SubtractInk"}, {"address": "00061d0c", "name": "PackRgb565Void"}]
// refs: ["0x00031020", "0x00061d0c", "0x000e3b14", "0x000e3b70", "0x000e3ba0", "0x000e3bd0", "0x000e3be4", "0x000e3c08", "0x000e3c60", "0x000e3c80", "0x000e3da4", "0x000e3db0", "0x000e3dd8", "0x000e3e00", "0x000e3e50", "0x000e4824", "0x000f2ffc", "0x000f302c", "0x000f305c", "0x000f308c"]


// Ink: read previous destination interior pixels and darken four neighbors in current destination
// when all channels are <= thresholds. Any channel above its threshold clears completed.
// Source/orientation unused. Stack thresholds -0x19/-0x1a/-0x1b are red/green/blue. Mode 1/2/3 sets
// red/blue/green respectively to 255; others use 32. Ink colors remain (0,16,16), (16,16,0),
// (16,0,16), default (16,16,16). Completion reenables four engine hooks.

void InkShader_Render(InkShader *this,void *source,uint *destination)

{
  uint uVar1;
  uint inner;
  uint outer;
  uint *previous;
  uint *current;
  ushort auStack_28 [4];
  byte redThreshold;
  byte greenThreshold;
  byte blueThreshold;
  uint *currentDestination;
  void *sourceCopy;
  InkShader *shaderCopy;
  
  if (this->nActive != 0) {
    this->nCompleted = 1;
    blueThreshold = 0x20;
    greenThreshold = 0x20;
    redThreshold = 0x20;
    currentDestination = destination;
    sourceCopy = source;
    shaderCopy = this;
    Color565_Ctor((undefined1 *)auStack_28);
    if (shaderCopy->nMode == 1) {
      PackRgb565Void((uint8_t *)auStack_28,0,0x10,0x10);
                    // Mode 1 stores 0xff to stack -0x19, the RED threshold consumed at 0xe3ca8. The
                    // former blue-threshold comment was incorrect.
      blueThreshold = 0xff;
    }
    else if (shaderCopy->nMode == 2) {
      PackRgb565Void((uint8_t *)auStack_28,0x10,0x10,0);
                    // Mode 2 stores 0xff to stack -0x1b, the BLUE threshold consumed at 0xe3cdc.
                    // The former red-threshold comment was incorrect.
      redThreshold = 0xff;
    }
    else if (shaderCopy->nMode == 3) {
      PackRgb565Void((uint8_t *)auStack_28,0x10,0,0x10);
      greenThreshold = 0xff;
    }
    else {
      PackRgb565Void((uint8_t *)auStack_28,0x10,0x10,0x10);
    }
    if (shaderCopy->pPreviousDestination == (uint *)0x0) {
      shaderCopy->pPreviousDestination = currentDestination;
    }
    previous = shaderCopy->pPreviousDestination;
    shaderCopy->pPreviousDestination = currentDestination;
    current = currentDestination + (shaderCopy->base).nHeight + 1;
    previous = previous + (shaderCopy->base).nHeight + 1;
    for (outer = 1; outer < (shaderCopy->base).nWidth - 1U; outer = outer + 1) {
      for (inner = 1; inner < (shaderCopy->base).nHeight - 1U; inner = inner + 1) {
        if ((((uint)blueThreshold < (*previous & 0xff0000) >> 0x10) ||
            ((uint)greenThreshold < (*previous & 0xff00) >> 8)) ||
           ((uint)redThreshold < (*previous & 0xff))) {
          shaderCopy->nCompleted = 0;
        }
        else {
          uVar1 = InkShader_SubtractInk(previous + 1,auStack_28);
          current[1] = uVar1;
          uVar1 = InkShader_SubtractInk(previous + -1,auStack_28);
          current[-1] = uVar1;
          uVar1 = InkShader_SubtractInk(previous + (shaderCopy->base).nHeight,auStack_28);
          current[(shaderCopy->base).nHeight] = uVar1;
          uVar1 = InkShader_SubtractInk(previous + -(shaderCopy->base).nHeight,auStack_28);
          current[-(shaderCopy->base).nHeight] = uVar1;
        }
        current = current + 1;
        previous = previous + 1;
      }
      current = current + 2;
      previous = previous + 2;
    }
    if (shaderCopy->nCompleted != 0) {
      Engine_SetPreUpdateEnabled(shaderCopy->pEngine,1);
      Engine_SetPostUpdateEnabled(shaderCopy->pEngine,1);
      Engine_SetSubmitEnabled(shaderCopy->pEngine,1);
      Engine_SetPrepareEnabled(shaderCopy->pEngine,1);
    }
  }
  return;
}


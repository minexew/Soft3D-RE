// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000dbf3c
// Existing name: Things_StartDestruction
// Exact native signature: void __stdcall Things_StartDestruction(Things * this, ushort duration)
// Body: 0x000dbf3c..0x000dbf8f
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: []
// refs: []


// Sets destroying=true, stores signed-16-bit duration, and resets timer.

void Things_StartDestruction(Things *this,ushort duration)

{
  this->nDestroying = 1;
  this->nDestructionDuration = duration;
  this->nDestructionTimer = 0;
  return;
}


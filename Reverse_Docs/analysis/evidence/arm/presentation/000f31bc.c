// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000f31bc
// Existing name: Engine_LimitFrameRate
// Exact native signature: void __stdcall Engine_LimitFrameRate(Engine * this)
// Body: 0x000f31bc..0x000f324b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000f2ec4", "name": "Engine_RunFrame"}]
// callees: [{"address": "000a72ac", "name": "GetCurTime"}, {"address": "000a73a8", "name": "Sleep"}]
// refs: ["0x000a72ac", "0x000a73a8", "0x000f3230"]


// Verified wrapping microsecond limiter.
// Stores current tick at +0x10, computes elapsed=current-previous(+0xc) with 32-bit subtraction,
// skips sleep for signed-negative elapsed, uses unsigned elapsed<interval(+0x1c), then stores a
// fresh tick at +0xc.

void Engine_LimitFrameRate(Engine *this)

{
  uint32_t uVar1;
  uint uVar2;
  
  uVar1 = GetCurTime(&this->timeSource);
  this->dwFrameStart = uVar1;
  uVar2 = this->dwFrameStart - this->dwPreviousFrameStart;
  if ((-1 < (int)uVar2) && (uVar2 < this->dwFrameIntervalMicroseconds)) {
    Sleep(this->dwFrameIntervalMicroseconds - uVar2);
  }
  uVar1 = GetCurTime(&this->timeSource);
  this->dwPreviousFrameStart = uVar1;
  return;
}


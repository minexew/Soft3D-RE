// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x0003261c
// Existing name: Things_SaveState
// Exact native signature: void __stdcall Things_SaveState(Things * this, OutputStream * stream)
// Body: 0x0003261c..0x0003276b
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000828a0", "name": "Breakable_SaveState"}, {"address": "0003fa1c", "name": "Pickable_SaveState"}, {"address": "00032544", "name": "Pushable_SaveState"}]
// callees: [{"address": "00118de8", "name": "OutputStream_WriteByte"}, {"address": "00118eb8", "name": "OutputStream_WriteInt16BE"}, {"address": "00118fcc", "name": "OutputStream_WriteInt32BE"}, {"address": "00119150", "name": "OutputStream_WriteWideString"}, {"address": "00026750", "name": "Resource_GetDirectory"}, {"address": "00026778", "name": "Resource_GetName"}, {"address": "000263b8", "name": "VisUnit_SaveState"}]
// refs: ["0x000263b8", "0x00026750", "0x00026778", "0x000326a0", "0x000326ac", "0x00032704", "0x00032710", "0x00118de8", "0x00118eb8", "0x00118fcc", "0x00119150"]


// Things extension after VisUnit: alternate model and animation name/directory pairs, destroying
// int32, destruction duration/timer int16, then the opaque serialized native word at +0x67c. The
// transient BSP leaf pointer is separately stored at +0x680 and is not serialized.

void Things_SaveState(Things *this,OutputStream *stream)

{
  wchar16 *pwVar1;
  
  VisUnit_SaveState((VisUnit *)this,stream);
  if (this->pAlternateObject == (Object *)0x0) {
    OutputStream_WriteByte(stream,0);
  }
  else {
    OutputStream_WriteByte(stream,1);
    pwVar1 = (wchar16 *)Resource_GetName((int)this->pAlternateObject->pModel);
    OutputStream_WriteWideString(stream,pwVar1);
    pwVar1 = (wchar16 *)Resource_GetDirectory((int)this->pAlternateObject->pModel);
    OutputStream_WriteWideString(stream,pwVar1);
  }
  if (this->pAlternateAnimation == (Animation *)0x0) {
    OutputStream_WriteByte(stream,0);
  }
  else {
    OutputStream_WriteByte(stream,1);
    pwVar1 = (wchar16 *)Resource_GetName((int)this->pAlternateAnimation);
    OutputStream_WriteWideString(stream,pwVar1);
    pwVar1 = (wchar16 *)Resource_GetDirectory((int)this->pAlternateAnimation);
    OutputStream_WriteWideString(stream,pwVar1);
  }
  OutputStream_WriteInt32BE(stream,this->nDestroying);
  OutputStream_WriteInt16BE(stream,this->nDestructionDuration);
  OutputStream_WriteInt16BE(stream,this->nDestructionTimer);
  OutputStream_WriteInt32BE(stream,this->nSerialized67c);
  return;
}


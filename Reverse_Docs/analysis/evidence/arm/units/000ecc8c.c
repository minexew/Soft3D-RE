// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000ecc8c
// Existing name: MsgReceiver_AddMessage
// Exact native signature: void __stdcall MsgReceiver_AddMessage(MsgReceiver * this, uint type, uint value, uint data)
// Body: 0x000ecc8c..0x000ecd57
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "000ece68", "name": "MsgReceiverInterface_SendMessage"}]
// callees: []
// refs: []


// Appends a 12-byte message and increments the count. Original has no capacity check; portable code
// bounds it to 20.

void MsgReceiver_AddMessage(MsgReceiver *this,uint type,uint value,uint data)

{
  this->aMessages[this->nMessageCount].dwType = type;
  this->aMessages[this->nMessageCount].dwValue = value;
  this->aMessages[this->nMessageCount].dwData = data;
  this->nMessageCount = this->nMessageCount + 1;
  return;
}


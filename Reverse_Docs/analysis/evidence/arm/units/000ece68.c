// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000ece68
// Existing name: MsgReceiverInterface_SendMessage
// Exact native signature: void __stdcall MsgReceiverInterface_SendMessage(MsgReceiverInterface * receiver, uint type, uint value, uint data)
// Body: 0x000ece68..0x000ececf
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "000ecc8c", "name": "MsgReceiver_AddMessage"}]
// refs: ["0x000ecc8c", "0x000ecec8"]


// Calls virtual slot 2 and appends only when a queue is returned.

void MsgReceiverInterface_SendMessage(MsgReceiverInterface *receiver,uint type,uint value,uint data)

{
  MsgReceiver *this;
  
  this = (MsgReceiver *)(**(code **)((int)receiver->pVtable + 8))(receiver);
  if (this != (MsgReceiver *)0x0) {
    MsgReceiver_AddMessage(this,type,value,data);
  }
  return;
}


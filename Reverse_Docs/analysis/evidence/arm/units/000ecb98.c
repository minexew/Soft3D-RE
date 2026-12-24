// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x000ecb98
// Existing name: MsgReceiver_Ctor
// Exact native signature: MsgReceiver * __stdcall MsgReceiver_Ctor(MsgReceiver * this)
// Body: 0x000ecb98..0x000ecbdb
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: []
// callees: [{"address": "00026c40", "name": "MsgReceiverInterface_Ctor"}]
// refs: ["0x00026c40", "0x000ecbdc", "0x000ecdb0<0x0015cd78", "0x00154d78", "0x0015cd78<0x000ecbdc"]


// Initializes an empty 20-message queue; message storage itself is not cleared.

MsgReceiver * MsgReceiver_Ctor(MsgReceiver *this)

{
  MsgReceiverInterface_Ctor(&this->base_MsgReceiverInterface);
  (this->base_MsgReceiverInterface).pVtable = PTR_vtable_MsgReceiver_functions_000ecbdc;
  this->nMessageCount = 0;
  return this;
}


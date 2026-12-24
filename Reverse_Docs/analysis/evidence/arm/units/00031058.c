// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00031058
// Existing name: PlayerStateSet_Ctor
// Exact native signature: PlayerStateSet * __stdcall PlayerStateSet_Ctor(PlayerStateSet * this)
// Body: 0x00031058..0x000311bb
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0002a0f4", "name": "Scene_Ctor"}, {"address": "00029abc", "name": "Scene_CtorDuplicate"}]
// callees: [{"address": "000315bc", "name": "PlayerStateSet_CAttackA1_Ctor"}, {"address": "00031580", "name": "PlayerStateSet_CAttackA2_Ctor"}, {"address": "00031544", "name": "PlayerStateSet_CAttackA3_Ctor"}, {"address": "00031508", "name": "PlayerStateSet_CAttackB1_Ctor"}, {"address": "000314cc", "name": "PlayerStateSet_CAttackB2_Ctor"}, {"address": "00031490", "name": "PlayerStateSet_CAttackB3_Ctor"}, {"address": "00031454", "name": "PlayerStateSet_CAttackC1_Ctor"}, {"address": "00031418", "name": "PlayerStateSet_CAttackC2_Ctor"}, {"address": "000313dc", "name": "PlayerStateSet_CAttackC3_Ctor"}, {"address": "000312b0", "name": "PlayerStateSet_CDie_Ctor"}, {"address": "000311c0", "name": "PlayerStateSet_CFPS_Ctor"}, {"address": "000311fc", "name": "PlayerStateSet_CHide_Ctor"}, {"address": "00031364", "name": "PlayerStateSet_CHurt2_Ctor"}, {"address": "00031328", "name": "PlayerStateSet_CHurt3_Ctor"}, {"address": "000312ec", "name": "PlayerStateSet_CHurt4_Ctor"}, {"address": "000313a0", "name": "PlayerStateSet_CHurt_Ctor"}, {"address": "00031274", "name": "PlayerStateSet_CPush_Ctor"}, {"address": "00031238", "name": "PlayerStateSet_CQTE_Ctor"}, {"address": "000315f8", "name": "PlayerStateSet_CRun_Ctor"}, {"address": "00031634", "name": "PlayerStateSet_CStand_Ctor"}, {"address": "00031670", "name": "StateSet_Player_Ctor"}]
// refs: ["0x000311bc", "0x000311c0", "0x000311fc", "0x00031238", "0x00031274", "0x000312b0", "0x000312ec", "0x00031328", "0x00031364", "0x000313a0", "0x000313dc", "0x00031418", "0x00031454", "0x00031490", "0x000314cc", "0x00031508", "0x00031544", "0x00031580", "0x000315bc", "0x000315f8", "0x00031634", "0x00031670", "0x00032c24<0x0013d318", "0x0013d318<0x000311bc"]


PlayerStateSet * PlayerStateSet_Ctor(PlayerStateSet *this)

{
  StateSet_Player_Ctor((StateSet_Player *)this);
  this->pVtable = PTR_vtable_PlayerStateSet_functions_000311bc;
  PlayerStateSet_CStand_Ctor((undefined4 *)this->aEmbeddedStates);
  PlayerStateSet_CRun_Ctor((undefined4 *)(this->aEmbeddedStates + 0xc));
  PlayerStateSet_CAttackA1_Ctor((undefined4 *)(this->aEmbeddedStates + 0x18));
  PlayerStateSet_CAttackA2_Ctor((undefined4 *)(this->aEmbeddedStates + 0x24));
  PlayerStateSet_CAttackA3_Ctor((undefined4 *)(this->aEmbeddedStates + 0x30));
  PlayerStateSet_CAttackB1_Ctor((undefined4 *)(this->aEmbeddedStates + 0x3c));
  PlayerStateSet_CAttackB2_Ctor((undefined4 *)(this->aEmbeddedStates + 0x48));
  PlayerStateSet_CAttackB3_Ctor((undefined4 *)(this->aEmbeddedStates + 0x54));
  PlayerStateSet_CAttackC1_Ctor((undefined4 *)(this->aEmbeddedStates + 0x60));
  PlayerStateSet_CAttackC2_Ctor((undefined4 *)(this->aEmbeddedStates + 0x6c));
  PlayerStateSet_CAttackC3_Ctor((undefined4 *)(this->aEmbeddedStates + 0x78));
  PlayerStateSet_CHurt_Ctor((undefined4 *)(this->aEmbeddedStates + 0x84));
  PlayerStateSet_CHurt2_Ctor((undefined4 *)(this->aEmbeddedStates + 0x90));
  PlayerStateSet_CHurt3_Ctor((undefined4 *)(this->aEmbeddedStates + 0x9c));
  PlayerStateSet_CHurt4_Ctor((undefined4 *)(this->aEmbeddedStates + 0xa8));
  PlayerStateSet_CDie_Ctor((undefined4 *)(this->aEmbeddedStates + 0xb4));
  PlayerStateSet_CPush_Ctor((undefined4 *)(this->aEmbeddedStates + 0xc0));
  PlayerStateSet_CQTE_Ctor((undefined4 *)(this->aEmbeddedStates + 0xcc));
  PlayerStateSet_CHide_Ctor((undefined4 *)(this->aEmbeddedStates + 0xd8));
  PlayerStateSet_CFPS_Ctor((undefined4 *)(this->aEmbeddedStates + 0xe4));
  return this;
}


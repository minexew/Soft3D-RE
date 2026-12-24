// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00032c50
// Existing name: PlayerStateSet_InitializeStates
// Exact native signature: void __stdcall PlayerStateSet_InitializeStates(PlayerStateSet * this, Player * owner)
// Body: 0x00032c50..0x00032dfb
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 231, "saved_time": 1797243878478, "token": "1797243878478:f9cca9e6:231", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0002bd6c", "name": "Scene_CreatePlayer"}]
// callees: [{"address": "000a76dc", "name": "FillMemory"}, {"address": "00036e74", "name": "PlayerStateSet_CAttackA1_Register"}, {"address": "00036e24", "name": "PlayerStateSet_CAttackA2_Register"}, {"address": "00036dd4", "name": "PlayerStateSet_CAttackA3_Register"}, {"address": "00036d84", "name": "PlayerStateSet_CAttackB1_Register"}, {"address": "00036d34", "name": "PlayerStateSet_CAttackB2_Register"}, {"address": "00036ce4", "name": "PlayerStateSet_CAttackB3_Register"}, {"address": "00036c94", "name": "PlayerStateSet_CAttackC1_Register"}, {"address": "00036c44", "name": "PlayerStateSet_CAttackC2_Register"}, {"address": "00036bf4", "name": "PlayerStateSet_CAttackC3_Register"}, {"address": "00036a64", "name": "PlayerStateSet_CDie_Register"}, {"address": "00036924", "name": "PlayerStateSet_CFPS_Register"}, {"address": "00036974", "name": "PlayerStateSet_CHide_Register"}, {"address": "00036b54", "name": "PlayerStateSet_CHurt2_Register"}, {"address": "00036b04", "name": "PlayerStateSet_CHurt3_Register"}, {"address": "00036ab4", "name": "PlayerStateSet_CHurt4_Register"}, {"address": "00036ba4", "name": "PlayerStateSet_CHurt_Register"}, {"address": "00036a14", "name": "PlayerStateSet_CPush_Register"}, {"address": "000369c4", "name": "PlayerStateSet_CQTE_Register"}, {"address": "00036ec4", "name": "PlayerStateSet_CRun_Register"}, {"address": "00036f14", "name": "State_Player_Register"}]
// refs: ["0x00036924", "0x00036974", "0x000369c4", "0x00036a14", "0x00036a64", "0x00036ab4", "0x00036b04", "0x00036b54", "0x00036ba4", "0x00036bf4", "0x00036c44", "0x00036c94", "0x00036ce4", "0x00036d34", "0x00036d84", "0x00036dd4", "0x00036e24", "0x00036e74", "0x00036ec4", "0x00036f14", "0x000a76dc"]


// Registers stand/run, nine attacks, four hurts, death, push, QTE, hide, and FPS in slots 0..19.

void PlayerStateSet_InitializeStates(PlayerStateSet *this,Player *owner)

{
  FillMemory(this->aStates,0,0x400);
  State_Player_Register(this->aEmbeddedStates,this);
  PlayerStateSet_CRun_Register(this->aEmbeddedStates + 0xc,this);
  PlayerStateSet_CAttackA1_Register(this->aEmbeddedStates + 0x18,this);
  PlayerStateSet_CAttackA2_Register(this->aEmbeddedStates + 0x24,this);
  PlayerStateSet_CAttackA3_Register(this->aEmbeddedStates + 0x30,this);
  PlayerStateSet_CAttackB1_Register(this->aEmbeddedStates + 0x3c,this);
  PlayerStateSet_CAttackB2_Register(this->aEmbeddedStates + 0x48,this);
  PlayerStateSet_CAttackB3_Register(this->aEmbeddedStates + 0x54,this);
  PlayerStateSet_CAttackC1_Register(this->aEmbeddedStates + 0x60,this);
  PlayerStateSet_CAttackC2_Register(this->aEmbeddedStates + 0x6c,this);
  PlayerStateSet_CAttackC3_Register(this->aEmbeddedStates + 0x78,this);
  PlayerStateSet_CHurt_Register(this->aEmbeddedStates + 0x84,this);
  PlayerStateSet_CHurt2_Register(this->aEmbeddedStates + 0x90,this);
  PlayerStateSet_CHurt3_Register(this->aEmbeddedStates + 0x9c,this);
  PlayerStateSet_CHurt4_Register(this->aEmbeddedStates + 0xa8,this);
  PlayerStateSet_CDie_Register(this->aEmbeddedStates + 0xb4,this);
  PlayerStateSet_CPush_Register(this->aEmbeddedStates + 0xc0,this);
  PlayerStateSet_CQTE_Register(this->aEmbeddedStates + 0xcc,this);
  PlayerStateSet_CHide_Register(this->aEmbeddedStates + 0xd8,this);
  PlayerStateSet_CFPS_Register(this->aEmbeddedStates + 0xe4,this);
  return;
}


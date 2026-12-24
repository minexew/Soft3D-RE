// Program: /7days.bin (display out.bin), ARM:LE:32:v5t LE
// Tool: get_functions; corrected native offset: 0x00088594
// Existing name: InitializeSoundResourceNames
// Exact native signature: void __stdcall InitializeSoundResourceNames(void * gameEngine)
// Body: 0x00088594..0x000890c7
// Revision: {"decompiled": true, "epoch": "f9cca9e6", "modification_number": 211, "saved_time": 1797237795372, "token": "1797237795372:f9cca9e6:211", "unsaved_changes": false}
// labels: []
// callers: [{"address": "0006ebc0", "name": "GameEngine_Init"}]
// callees: [{"address": "00098bd4", "name": "CopyWideString"}]
// refs: ["0x00000000<0x0013aa3c<0x0013aacc<0x0013abfc<0x0013ac48<0x0013ae74<0x0013af68<0x0013b054<0x0013b1a0<0x00142c8c", "0x00000004<0x0013acf8", "0x00000007<0x0013b1bc", "0x00000008<0x0013a984", "0x00000010<0x0013aa60<0x0013aec4", "0x00000014<0x0013ae54", "0x00000016<0x0013b1f8", "0x00000100<0x0013b270", "0x00008020<0x0013acc4", "0x00008400", "0x00009900", "0x0000ec80<0x0013af08", "0x0000edbc<0x0013aee8", "0x0000f3d4<0x0013af48", "0x0000f8a8<0x0013af28", "0x0000fe18<0x0013b134", "0x00010000<0x0013ad30", "0x0001073c<0x0013b158", "0x00011918<0x0013b0e0", "0x000119ac<0x0013b2ac", "0x000121cc<0x0013b328", "0x000123a4<0x0013b2ec", "0x000134ec<0x0013b34c", "0x000721b8<0x0013b0c0", "0x000759fc<0x0013b2c8", "0x00077950<0x0013b114", "0x000779b0<0x0013b308", "0x0008007f<0x0013af88<0x0013afc4", "0x00080800<0x0013aaa8", "0x00080810<0x0013aa7c", "0x000890c8", "0x000890cc", "0x000890d0", "0x000890d4", "0x000890d8", "0x000890dc", "0x000890e0", "0x000890e4", "0x000890e8", "0x000890ec", "0x000890f0", "0x000890f4", "0x000890f8", "0x000890fc", "0x00089100", "0x00089104", "0x00089108", "0x0008910c", "0x00089110", "0x00089114", "0x00089118", "0x0008911c", "0x00089120", "0x00089124", "0x00089128", "0x0008912c", "0x00089130", "0x00089134", "0x00089138", "0x0008913c", "0x00089140", "0x00089144", "0x00089148", "0x0008914c", "0x00089150", "0x00089154", "0x00089158", "0x0008915c", "0x00089160", "0x00089164", "0x00089168", "0x0008916c", "0x00089170", "0x00089174", "0x00089178", "0x0008917c", "0x00089180", "0x00089184", "0x00089188", "0x0008918c", "0x00089190", "0x00089194", "0x00089198", "0x0008919c", "0x000891a0", "0x000891a4", "0x000891a8", "0x000891ac", "0x000891b0", "0x000891b4", "0x000891b8", "0x000891bc", "0x000891c0", "0x000891c4", "0x000891c8", "0x000891cc", "0x000891d0", "0x000891d4", "0x000891d8", "0x000891dc", "0x000891e0", "0x000891e4", "0x000891e8", "0x000891ec", "0x000891f0", "0x000891f4", "0x000891f8", "0x000891fc", "0x00089200", "0x00089204", "0x00089208", "0x0008920c", "0x00089210", "0x00089214", "0x00089218", "0x0008921c", "0x00089220", "0x00089224", "0x00089228", "0x0008922c", "0x00089230", "0x00089234", "0x00098bd4", "0x000e6b78<0x0013b100", "0x0013a904", "0x0013a918", "0x0013a934", "0x0013a94c", "0x0013a960", "0x0013a970", "0x0013a984", "0x0013a998", "0x0013a9b0", "0x0013a9cc", "0x0013a9f0", "0x0013aa1c", "0x0013aa3c", "0x0013aa60", "0x0013aa7c", "0x0013aaa8", "0x0013aacc", "0x0013aaf0", "0x0013ab10", "0x0013ab2c", "0x0013ab44", "0x0013ab58", "0x0013ab78", "0x0013ab98", "0x0013abb4", "0x0013abcc", "0x0013abe0", "0x0013abfc", "0x0013ac24", "0x0013ac48", "0x0013ac6c", "0x0013ac8c", "0x0013ac90", "0x0013acac", "0x0013acc4", "0x0013ace0", "0x0013acf8", "0x0013ad14", "0x0013ad30", "0x0013ad48", "0x0013ad68", "0x0013ad88", "0x0013ada4", "0x0013adbc", "0x0013add4", "0x0013ade4<0x0013adbc", "0x0013adec", "0x0013ae0c", "0x0013ae30", "0x0013ae54", "0x0013ae74", "0x0013ae9c", "0x0013aec4", "0x0013aee8", "0x0013af08", "0x0013af28", "0x0013af48", "0x0013af68", "0x0013af88", "0x0013af94<0x0013afa8", "0x0013afa8", "0x0013afc4", "0x0013afe0", "0x0013affc", "0x0013b01c", "0x0013b038", "0x0013b054", "0x0013b06c", "0x0013b084", "0x0013b09c", "0x0013b0c0", "0x0013b0e0", "0x0013b100", "0x0013b114", "0x0013b134", "0x0013b158", "0x0013b17c", "0x0013b1a0", "0x0013b1bc", "0x0013b1dc", "0x0013b1f8", "0x0013b218", "0x0013b234", "0x0013b250", "0x0013b270", "0x0013b28c", "0x0013b2ac", "0x0013b2c8", "0x0013b2ec", "0x0013b308", "0x0013b328", "0x0013b34c", "0x0013b36c", "0x0013b380", "0x00142904<0x000890c8", "0x00142918<0x000890cc", "0x00142934<0x000890d0", "0x0014294c<0x000890d4", "0x00142960<0x000890d8", "0x00142970<0x000890dc", "0x00142984<0x000890e0", "0x00142998<0x000890e4", "0x001429b0<0x000890e8", "0x001429cc<0x000890ec", "0x001429f0<0x000890f0", "0x00142a1c<0x000890f4", "0x00142a3c<0x000890f8", "0x00142a60<0x000890fc", "0x00142a7c<0x00089100", "0x00142aa8<0x00089104", "0x00142acc<0x00089108", "0x00142af0<0x0008910c", "0x00142b10<0x00089110", "0x00142b2c<0x00089114", "0x00142b44<0x00089118", "0x00142b58<0x0008911c", "0x00142b78<0x00089120", "0x00142b98<0x00089124", "0x00142bb4<0x00089128", "0x00142bcc<0x0008912c", "0x00142be0<0x00089130", "0x00142bfc<0x00089134", "0x00142c24<0x00089138", "0x00142c48<0x0008913c", "0x00142c6c<0x00089140", "0x00142c8c<0x00089144", "0x00142c90<0x00089148", "0x00142cac<0x0008914c", "0x00142cc4<0x00089150", "0x00142ce0<0x00089154", "0x00142cf8<0x00089158", "0x00142d14<0x0008915c", "0x00142d30<0x00089160", "0x00142d48<0x00089164", "0x00142d68<0x00089168", "0x00142d88<0x0008916c", "0x00142da4<0x00089170", "0x00142dbc<0x00089174", "0x00142dd4<0x00089178", "0x00142dec<0x0008917c", "0x00142e0c<0x00089180", "0x00142e30<0x00089184", "0x00142e54<0x00089188", "0x00142e74<0x0008918c", "0x00142e9c<0x00089190", "0x00142ec4<0x00089194", "0x00142ee8<0x00089198", "0x00142f08<0x0008919c", "0x00142f28<0x000891a0", "0x00142f48<0x000891a4", "0x00142f68<0x000891a8", "0x00142f88<0x000891ac", "0x00142fa8<0x000891b0", "0x00142fc4<0x000891b4", "0x00142fe0<0x000891b8", "0x00142ffc<0x000891bc", "0x0014301c<0x000891c0", "0x00143038<0x000891c4", "0x00143054<0x000891c8", "0x0014306c<0x000891cc", "0x00143084<0x000891d0", "0x0014309c<0x000891d4", "0x001430c0<0x000891d8", "0x001430e0<0x000891dc", "0x00143100<0x000891e0", "0x00143114<0x000891e4", "0x00143134<0x000891e8", "0x00143158<0x000891ec", "0x0014317c<0x000891f0", "0x001431a0<0x000891f4", "0x001431bc<0x000891f8", "0x001431dc<0x000891fc", "0x001431f8<0x00089200", "0x00143218<0x00089204", "0x00143234<0x00089208", "0x00143250<0x0008920c", "0x00143270<0x00089210", "0x0014328c<0x00089214", "0x001432ac<0x00089218", "0x001432c8<0x0008921c", "0x001432ec<0x00089220", "0x00143308<0x00089224", "0x00143328<0x00089228", "0x0014334c<0x0008922c", "0x0014336c<0x00089230", "0x00143380<0x00089234", "0x001467b0<0x0013adec"]


// Native sound order: Victor occupies indices 110-118, followed by Bully encounter sounds 119-127.
// BullyDay5 uses 128-140.

void InitializeSoundResourceNames(void *gameEngine)

{
  CopyWideString((wchar16 *)((int)gameEngine + 0x8328),(wchar16 *)PTR_u_ui_select_000890c8);
  CopyWideString((wchar16 *)((int)gameEngine + 0x83a8),(wchar16 *)PTR_u_ui_selectitem_000890cc);
  CopyWideString((wchar16 *)((int)gameEngine + 0x8428),(wchar16 *)PTR_u_ui_confirm_000890d0);
  CopyWideString((wchar16 *)((int)gameEngine + 0x84a8),(wchar16 *)PTR_u_ui_cancel_000890d4);
  CopyWideString((wchar16 *)((int)gameEngine + 0x8528),(wchar16 *)PTR_u_ui_item_000890d8);
  CopyWideString((wchar16 *)((int)gameEngine + 0x85a8),(wchar16 *)PTR_u_ui_false_000890dc);
  CopyWideString((wchar16 *)((int)gameEngine + 0x8628),(wchar16 *)PTR_u_ui_paper_000890e0);
  CopyWideString((wchar16 *)((int)gameEngine + 0x86a8),(wchar16 *)PTR_u_t_lock_open_000890e4);
  CopyWideString((wchar16 *)((int)gameEngine + 0x8728),(wchar16 *)PTR_u_t_lock_close_000890e8);
  CopyWideString((wchar16 *)((int)gameEngine + 0x87a8),(wchar16 *)PTR_u_t_loaddoor_small_000890ec);
  CopyWideString((wchar16 *)((int)gameEngine + 0x8828),
                 (wchar16 *)PTR_u_t_loaddoor_metalsmall_000890f0);
  CopyWideString((wchar16 *)((int)gameEngine + 0x88a8),(wchar16 *)PTR_u_t_loaddoor_big_000890f4);
  CopyWideString((wchar16 *)((int)gameEngine + 0x8928),(wchar16 *)PTR_u_t_loaddoor_broken_000890f8);
  CopyWideString((wchar16 *)((int)gameEngine + 0x89a8),(wchar16 *)PTR_u_t_loadstairs_000890fc);
  CopyWideString((wchar16 *)((int)gameEngine + 0x8a28),
                 (wchar16 *)PTR_u_t_door_close_small01_00089100);
  CopyWideString((wchar16 *)((int)gameEngine + 0x8aa8),(wchar16 *)PTR_u_t_doormetal_close_00089104);
  CopyWideString((wchar16 *)((int)gameEngine + 0x8b28),(wchar16 *)PTR_u_t_door_close_big_00089108);
  CopyWideString((wchar16 *)((int)gameEngine + 0x8ba8),(wchar16 *)PTR_u_t_loadventpipe_0008910c);
  CopyWideString((wchar16 *)((int)gameEngine + 0x8c28),(wchar16 *)PTR_u_t_loadladder_00089110);
  CopyWideString((wchar16 *)((int)gameEngine + 0x8ca8),(wchar16 *)PTR_u_c_ken_jump_00089114);
  CopyWideString((wchar16 *)((int)gameEngine + 0x8d28),(wchar16 *)PTR_u_c_ken_run_00089118);
  CopyWideString((wchar16 *)((int)gameEngine + 0x8da8),(wchar16 *)PTR_u_c_ken_atc_knife_0008911c);
  CopyWideString((wchar16 *)((int)gameEngine + 0x8e28),(wchar16 *)PTR_u_c_ken_atc_sword_00089120);
  CopyWideString((wchar16 *)((int)gameEngine + 0x8ea8),(wchar16 *)PTR_u_c_ken_atc_gun_00089124);
  CopyWideString((wchar16 *)((int)gameEngine + 0x8f28),(wchar16 *)PTR_u_c_ken_hurt_00089128);
  CopyWideString((wchar16 *)((int)gameEngine + 0x8fa8),(wchar16 *)PTR_u_c_ken_die_0008912c);
  CopyWideString((wchar16 *)((int)gameEngine + 0x9028),(wchar16 *)PTR_u_c_ken_breath_00089130);
  CopyWideString((wchar16 *)((int)gameEngine + 0x90a8),(wchar16 *)PTR_u_c_damnedken_whistle_00089134
                );
  CopyWideString((wchar16 *)((int)gameEngine + 0x9128),(wchar16 *)PTR_u_c_damnedken_laugh_00089138);
  CopyWideString((wchar16 *)((int)gameEngine + 0x91a8),(wchar16 *)PTR_u_c_damnedken_hurt_0008913c);
  CopyWideString((wchar16 *)((int)gameEngine + 0x9228),(wchar16 *)PTR_u_c_damnedken_die_00089140);
  CopyWideString((wchar16 *)((int)gameEngine + 0x92a8),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0x9328),(wchar16 *)PTR_u_c_biddy_walk_00089148);
  CopyWideString((wchar16 *)((int)gameEngine + 0x93a8),(wchar16 *)PTR_u_c_biddy_run_0008914c);
  CopyWideString((wchar16 *)((int)gameEngine + 0x9428),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0x94a8),(wchar16 *)PTR_u_c_biddy_hurt_00089150);
  CopyWideString((wchar16 *)((int)gameEngine + 0x9528),(wchar16 *)PTR_u_c_biddy_die_00089154);
  CopyWideString((wchar16 *)((int)gameEngine + 0x95a8),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0x9628),(wchar16 *)PTR_u_c_bully_walk_00089158);
  CopyWideString((wchar16 *)((int)gameEngine + 0x96a8),(wchar16 *)PTR_u_c_bully_walk_00089158);
  CopyWideString((wchar16 *)((int)gameEngine + 0x9728),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0x97a8),(wchar16 *)PTR_u_c_bully_hurt_0008915c);
  CopyWideString((wchar16 *)((int)gameEngine + 0x9828),(wchar16 *)PTR_u_c_bully_die_00089160);
  CopyWideString((wchar16 *)((int)gameEngine + 0x98a8),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0x9928),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0x99a8),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0x9a28),(wchar16 *)PTR_u_c_ghost_walk02_00089164);
  CopyWideString((wchar16 *)((int)gameEngine + 0x9aa8),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0x9b28),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0x9ba8),(wchar16 *)PTR_u_c_ghost_walk01_00089168);
  CopyWideString((wchar16 *)((int)gameEngine + 0x9c28),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0x9ca8),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0x9d28),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0x9da8),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0x9e28),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0x9ea8),(wchar16 *)PTR_u_c_lamper_die_0008916c);
  CopyWideString((wchar16 *)((int)gameEngine + 0x9f28),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0x9fa8),(wchar16 *)PTR_u_c_weed_walk_00089170);
  CopyWideString((wchar16 *)((int)gameEngine + 41000),(wchar16 *)PTR_u_c_weed_walk_00089170);
  CopyWideString((wchar16 *)((int)gameEngine + 0xa0a8),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0xa128),(wchar16 *)PTR_u_c_weed_hurt_00089174);
  CopyWideString((wchar16 *)((int)gameEngine + 0xa1a8),(wchar16 *)PTR_u_c_weed_die_00089178);
  CopyWideString((wchar16 *)((int)gameEngine + 0xa228),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0xa2a8),(wchar16 *)PTR_u_c_fatbiddy_run_0008917c);
  CopyWideString((wchar16 *)((int)gameEngine + 0xa328),(wchar16 *)PTR_u_c_fatbiddy_run_0008917c);
  CopyWideString((wchar16 *)((int)gameEngine + 0xa3a8),(wchar16 *)PTR_u_c_fatbiddy_attack_00089180);
  CopyWideString((wchar16 *)((int)gameEngine + 0xa428),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0xa4a8),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0xa528),(wchar16 *)PTR_u_c_fatbiddy_throw_00089184);
  CopyWideString((wchar16 *)((int)gameEngine + 0xa5a8),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0xa628),(wchar16 *)PTR_u_c_biddy_walk02_00089188);
  CopyWideString((wchar16 *)((int)gameEngine + 0xa6a8),(wchar16 *)PTR_u_c_biddy_run_0008914c);
  CopyWideString((wchar16 *)((int)gameEngine + 0xa728),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0xa7a8),(wchar16 *)PTR_u_c_biddy_hurt_00089150);
  CopyWideString((wchar16 *)((int)gameEngine + 0xa828),(wchar16 *)PTR_u_c_biddy_die_00089154);
  CopyWideString((wchar16 *)((int)gameEngine + 0xa8a8),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0xa928),(wchar16 *)PTR_u_c_wickedbiddy_walk_0008918c)
  ;
  CopyWideString((wchar16 *)((int)gameEngine + 0xa9a8),(wchar16 *)PTR_u_c_wickedbiddy_walk_0008918c)
  ;
  CopyWideString((wchar16 *)((int)gameEngine + 0xaa28),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0xaaa8),(wchar16 *)PTR_u_c_wickedbiddy_hurt_00089190)
  ;
  CopyWideString((wchar16 *)((int)gameEngine + 0xab28),(wchar16 *)PTR_u_c_wickedbiddy_die_00089194);
  CopyWideString((wchar16 *)((int)gameEngine + 0xaba8),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0xac28),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0xaca8),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0xad28),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0xada8),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0xae28),(wchar16 *)PTR_u_c_fatbiddy_throw_00089184);
  CopyWideString((wchar16 *)((int)gameEngine + 0xaea8),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0xaf28),(wchar16 *)PTR_u_c_innocent_walk_00089198);
  CopyWideString((wchar16 *)((int)gameEngine + 0xafa8),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0xb028),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0xb0a8),(wchar16 *)PTR_u_c_innocent_hurt_0008919c);
  CopyWideString((wchar16 *)((int)gameEngine + 0xb128),(wchar16 *)PTR_u_c_innocent_die_000891a0);
  CopyWideString((wchar16 *)((int)gameEngine + 0xb1a8),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0xb228),(wchar16 *)PTR_u_c_baron_walk01_000891a4);
  CopyWideString((wchar16 *)((int)gameEngine + 0xb2a8),(wchar16 *)PTR_u_c_baron_walk02_000891a8);
  CopyWideString((wchar16 *)((int)gameEngine + 0xb328),(wchar16 *)PTR_u_c_baron_attack_000891ac);
  CopyWideString((wchar16 *)((int)gameEngine + 0xb3a8),(wchar16 *)PTR_u_t_sword_drop_000891b0);
  CopyWideString((wchar16 *)((int)gameEngine + 0xb428),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0xb4a8),(wchar16 *)PTR_u_c_baron_hurt_000891b4);
  CopyWideString((wchar16 *)((int)gameEngine + 0xb528),(wchar16 *)PTR_u_c_baron_jump_000891b8);
  CopyWideString((wchar16 *)((int)gameEngine + 0xb5a8),(wchar16 *)PTR_u_h_door_metal01_000891bc);
  CopyWideString((wchar16 *)((int)gameEngine + 0xb628),(wchar16 *)PTR_u_c_baron_pain_000891c0);
  CopyWideString((wchar16 *)((int)gameEngine + 0xb6a8),(wchar16 *)PTR_u_t_swordbreak_000891c4);
  CopyWideString((wchar16 *)((int)gameEngine + 0xb728),(wchar16 *)PTR_u_c_baron_die_000891c8);
  CopyWideString((wchar16 *)((int)gameEngine + 0xb7a8),(wchar16 *)PTR_u_c_baron_walk02_000891a8);
  CopyWideString((wchar16 *)((int)gameEngine + 0xb828),(wchar16 *)PTR_u_c_sam_help_000891cc);
  CopyWideString((wchar16 *)((int)gameEngine + 0xb8a8),(wchar16 *)PTR_u_c_sam_fade_000891d0);
  CopyWideString((wchar16 *)((int)gameEngine + 0xb928),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0xbe28),(wchar16 *)PTR_u_c_bully_attack_a_000891d4);
  CopyWideString((wchar16 *)((int)gameEngine + 0xbea8),(wchar16 *)PTR_u_c_bully_rush_a_000891d8);
  CopyWideString((wchar16 *)((int)gameEngine + 0xbf28),(wchar16 *)PTR_u_c_bully_rush_b_000891dc);
  CopyWideString((wchar16 *)((int)gameEngine + 0xbfa8),(wchar16 *)PTR_u_h_wall01_000891e0);
  CopyWideString((wchar16 *)((int)gameEngine + 0xc028),(wchar16 *)PTR_u_c_bully_wail01_000891e4);
  CopyWideString((wchar16 *)((int)gameEngine + 0xc0a8),(wchar16 *)PTR_u_c_bully_throat01_000891e8);
  CopyWideString((wchar16 *)((int)gameEngine + 0xc128),(wchar16 *)PTR_u_c_bully_throat02_000891ec);
  CopyWideString((wchar16 *)((int)gameEngine + 0xc1a8),(wchar16 *)PTR_u_c_bully_throat03_000891f0);
  CopyWideString((wchar16 *)((int)gameEngine + 0xc228),(wchar16 *)PTR_u_c_bully_die02_000891f4);
  CopyWideString((wchar16 *)((int)gameEngine + 0xb9a8),(wchar16 *)PTR_u_c_victor_stand_000891f8);
  CopyWideString((wchar16 *)((int)gameEngine + 0xba28),(wchar16 *)PTR_u_c_victor_run_000891fc);
  CopyWideString((wchar16 *)((int)gameEngine + 0xbaa8),(wchar16 *)PTR_u_c_victor_run_000891fc);
  CopyWideString((wchar16 *)((int)gameEngine + 0xbb28),(wchar16 *)PTR_u_c_victor_attack_00089200);
  CopyWideString((wchar16 *)((int)gameEngine + 0xbba8),(wchar16 *)PTR_u_c_victor_hurt_00089204);
  CopyWideString((wchar16 *)((int)gameEngine + 0xbc28),(wchar16 *)PTR_u_c_victor_die_00089208);
  CopyWideString((wchar16 *)((int)gameEngine + 0xbca8),(wchar16 *)PTR_u_c_victor_shrink_0008920c);
  CopyWideString((wchar16 *)((int)gameEngine + 0xbd28),(wchar16 *)PTR_u_c_victor_jump_00089210);
  CopyWideString((wchar16 *)((int)gameEngine + 0xbda8),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0xc2a8),(wchar16 *)PTR_DAT_00089144);
  CopyWideString((wchar16 *)((int)gameEngine + 0xc328),(wchar16 *)PTR_u_c_bully_walk_00089158);
  CopyWideString((wchar16 *)((int)gameEngine + 0xc3a8),(wchar16 *)PTR_u_c_bully_walk_00089158);
  CopyWideString((wchar16 *)((int)gameEngine + 0xc428),(wchar16 *)PTR_u_c_bullysaw_high_00089214);
  CopyWideString((wchar16 *)((int)gameEngine + 0xc4a8),(wchar16 *)PTR_u_c_bully_hurt_0008915c);
  CopyWideString((wchar16 *)((int)gameEngine + 0xc528),(wchar16 *)PTR_u_c_bully_die_00089160);
  CopyWideString((wchar16 *)((int)gameEngine + 0xc5a8),(wchar16 *)PTR_u_c_bully_rush_a_000891d8);
  CopyWideString((wchar16 *)((int)gameEngine + 0xc628),(wchar16 *)PTR_u_c_bully_shake_00089218);
  CopyWideString((wchar16 *)((int)gameEngine + 0xc6a8),(wchar16 *)PTR_u_c_bullysaw_throat_0008921c);
  CopyWideString((wchar16 *)((int)gameEngine + 0xc728),(wchar16 *)PTR_u_h_electricsaw_00089220);
  CopyWideString((wchar16 *)((int)gameEngine + 0xc7a8),(wchar16 *)PTR_u_c_bullysaw_fall_00089224);
  CopyWideString((wchar16 *)((int)gameEngine + 0xc828),(wchar16 *)PTR_u_c_bullysaw_start_00089228);
  CopyWideString((wchar16 *)((int)gameEngine + 0xc8a8),(wchar16 *)PTR_u_c_bullysaw_low_0008922c);
  CopyWideString((wchar16 *)((int)gameEngine + 0xc928),(wchar16 *)PTR_u_a_getitem_00089230);
  CopyWideString((wchar16 *)((int)gameEngine + 0xc9a8),(wchar16 *)PTR_u_a_gunlevelup_00089234);
  return;
}


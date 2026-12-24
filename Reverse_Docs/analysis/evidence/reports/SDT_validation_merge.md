# SDT semantic validation merge

A3 reviewed all 11 rows: four REWRITE (352/353/354/361), four DELTA (355/358/359/362), two SAME
(356/360), and XBB-357 UNRESOLVED with a concrete alternate-address/thunk search. Ten pairs validated;
confidence is ten CONFIRMED and one SPECULATIVE.

A320 grammar is directly confirmed: LE32 texture count, records at input+4, 0x18 stride, BE lengths,
narrow names. No sound trailer is parsed and no explicit soundCount=0 store exists. A320 DialogManager
+0x2c is screen height 240 through the complete startup chain. Intern records are narrow 0x24 and omit
ARM length/null guards. Loader selection failure falls through on A320 versus early ARM return.

Ordinary GameState sounds use 0x40 narrow slots and measured 145 A320 copies versus 142 ARM copies:
e_wind01 before ui_select, three heart names after ui_paper, and omission of the empty post-c_sam_fade
slot. ui_select index 2 and t_lock_open index 12 replace ARM indices 1 and 8. This is a content/index
rewrite, not just narrow layout. The separate DialogManager wrapper XBB-357 remains unproven rather than
ARM-ONLY.

XBB-358 confirms removal of ARM's pre-load effects-volume guard at 0x00113974..988: A320 0x80a4b694
loads and may play at zero volume. XBB-359 confirms A320 Init has normal zero return without ARM's
message-file status 3. XBB-362 scales GameState names by 0x40 versus 0x80.

A0 updated `formats/sdt_format.md`, `engine/symbian3rd_audio.md`, and `engine/gameengine_api.md`.
Portable impact is version-delta for eight rows and none for SAME/unresolved. No compact parser,
zero-sound inference, or A320 guard removal was adopted portable.

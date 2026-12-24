# SDT and geometry-gap correspondence merge

A2 resolved 10 of 11 SDT targets and all three requested geometry gaps. All classes remain UNRESOLVED
pending A3 semantic validation; A2 REWRITE/DELTA proposals are triage.

SDT XBB-352..362: ten resolved pairs are in `SDT_resolved_manifest.jsonl`; XBB-357 remains unresolved in
`SDT_unresolved_manifest.jsonl` with a required moved/undefined/thunk search. A320 parsing is inlined at
0x80a63590 inside loader 0x80a634c0: LE32 count, records at input+4, 24-byte stride, BE lengths, narrow
names. No post-texture sound-count read or DialogManager sound-table initialization exists, and there is
no explicit soundCount=0 store. Ordinary indexed sounds use the separate GameState table at 0x80a9efbc
with 0x40 narrow slots initialized at 0x80a7d3a0. A2 also proposes an effects-volume guard DELTA at
AudioManager_PlaySoundByName 0x80a4b694. No compact parser or zero-sound behavior was enabled portable.

Geometry gaps: XBB-368 AxesMatrix maps inline at 0x80a6c9b0 with second caller evidence at 0x80a687d4;
XBB-344 negative-depth Orthographic maps 0x80a381ac; XBB-346 negative-depth PerspectiveTan maps
0x80a38dd0. All three await A3 in B03_part4_manifest.

Combined geometry scope now has 73 resolved roots out of 77 and four unresolved searches: FixedEqual,
TwistShader ExpandRgb565, Vec2 Length, and Vec2 Dot. This is a correspondence result, not a semantic
SAME claim or writeback approval.

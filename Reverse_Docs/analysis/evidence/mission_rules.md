# Shared mission rules

## Evidence, confidence, and ownership

Every claim/row cites ARM offset + A320 address + short excerpt or anchor description. Never invent
native results; `UNVERIFIED`/`unresolved` stay open until stated evidence is captured.

Confidence: `CONFIRMED` (at least two independent anchors + semantic check), `PROBABLE` (one strong
anchor + consistent structure), `SPECULATIVE`. MIPS writeback requires at least `PROBABLE`.
"Certainly different/missing/introduced" sections require `CONFIRMED`; everything else belongs in the
Candidates appendix.

Non-destructive rule: never delete/overwrite conflicting existing MIPS names/types/comments. Add a
`REVIEW:` comment + ledger conflict; A0 arbitrates. ARM-side edits are only for demonstrated errata.
Only A0 edits Reverse_Docs and merges the ledger; only A2 writes MIPS Ghidra; only A1 writes ARM Ghidra;
only A5 writes Reversed_Game. A3/A4 and all ungated proposals go to `.agent_work/outbox/`.

MCP discipline: batch queries; qualify every call with the exact target program; cache every
decompile/disasm/strings/xref dump under `.agent_work/<program>/<addr>.{c,asm,txt}` and reuse it.
Invalidate a function cache only after writeback to that function. Pass file paths, not pasted blobs.
After each writeback batch, read back and save that exact target program. Log writeback summaries for
A0. Cheap anchor/fingerprint passes precede pairwise decompilation; at most three decompile round trips
per function pair before classify-or-escalate. Timebox ambiguous matches to `UNRESOLVED` + concrete next
step. Checkpoint ledger proposals every 25–50 functions. Ledger + cache + outbox must support cold
resume.

Scope order: shared core first (resource parsing/streams -> geometry/math -> raster/renderer ->
units/game -> video/presentation), platform last. Compiler/CRT/soft-float helpers are `RUNTIME`, never
core delta claims.

## Ledger schema (one JSON object per line)

`id` (`XBB-NNN`), `arm_addr`, `mips_addr`, `class_method`, `proposed_name`, `subsystem`, `match`
(object with `confidence`, `anchors` array), `class` (taxonomy), `direction` (`ARM`, `MIPS`, `unknown`,
or `n/a`), `evidence_refs` (array), `portable_impact` (`none`, `errata`, `version-delta`, `platform`),
`actions_applied` (array), `status`, `owner`, `notes`.

Roles emit proposal JSONL in their own outbox. A0 alone merges into `.agent_work/ledger.jsonl` and
allocates final XBB IDs. A proposed row must not be represented as merged or applied.

## Cross-binary taxonomy

- `SAME`: semantics identical; idioms/register allocation differ.
- `ABI-COSMETIC`: difference fully explained by an ABI/compiler rule (cite the rule).
- `DELTA`: near-identical with a real change (bugfix, constant/threshold tweak, added guard, observably
  reordered logic). Pinpoint the exact semantic delta + direction evidence.
- `REWRITE`: substantially different implementation of the same role.
- `ARM-ONLY` / `MIPS-ONLY`: no counterpart after exhaustive search; must rule out inlining,
  tail-merge/thunks, helper outlining, and moved bodies (state how).
- `PLATFORM`: LCD/presentation, OS services, input/audio/file/timing glue. Map to
  `VID_impl`/`PlatformServices` contracts; do not line-diff.
- `RUNTIME`: compiler/libc/CRT/soft-float helpers.
- `UNRESOLVED`: insufficient evidence; stated next step required.

## Matching playbook (stop when confident; never match on decompiled C text alone)

1. RTTI/typeinfo names and vtable slot order/count (ARM RTTI doc vs MIPS typeinfo strings if present).
2. Unique strings + xref callers; resource magics (SAU/SOJ/SAI/STX) and parser constants; `res.spk` paths.
3. Rare 32-bit constants; fixed-point magic multipliers (ARM `smull/umull` vs MIPS `mult/mfhi` share
   magics).
4. Switch/jump-table shape (case count/value sets).
5. Call-graph neighborhood from known roots (`Engine::RunFrame/RenderFrame`, GameEngine ctor, loaders);
   leaf-first propagation.
6. CFG shape/size ratio, corroborative only.
7. Semantic spot-check, last resort.

Fingerprint (cheap, per function): sorted multisets of resolved 32-bit constants, callee IDs, string
refs, load/store offset histogram, branch/case counts. Equal fingerprints + anchors permit `SAME`
triage. "Certainly different" always needs a pinpointed semantic delta, never a fingerprint mismatch
alone.

## Semantic normalization before comparison

- ABI map: `r0-r3/lr` vs `a0-a3/ra`; returns `r0(:r1)` vs `v0(:v1)`; O32 shadow space `0-15($sp)`,
  stack args at `16($sp)+`.
- ARM predication/cond-exec vs MIPS `slt/sltu`+branch: compare condition semantics, not structure.
- ARM literal pools / `MOVW+MOVT` vs MIPS `lui+ori` / `lui+addiu`: compare resolved constants.
- Helper-call differences (soft-float, idiv, memcpy outlining) are `ABI-COSMETIC` unless values differ.
- Char signedness: ARM default unsigned, MIPS default signed. Sign extension around byte loads is an ABI
  artifact unless logic genuinely differs.
- Struct offsets are re-derived from MIPS `lw/sw/lhu/lbu`; never assume ARM padding.
- Tail calls/thunks (`bx`/`pop{pc}` vs `jr`) are edges, not bodies.

## Mandatory MIPS pitfalls checklist for A2/A3

1. Delay slots: the instruction after a branch/jump executes before the target; it belongs to the branch
   site, not the target block. Standard branches always execute it; "likely" variants
   (`beql/bnel/bltzl/bgezl/blezl/bgtzl`) nullify it when not taken. `jal/jalr` set `ra = PC+8`.
2. Ghidra lifts delay slots correctly; do not "fix" correct decompilation from naive listing reading.
   Conversely, `unaff_gp`/`in_t9`/phantom `uVar`s are ABI artifacts, not logic. Ambiguous control flow
   requires instruction/p-code checking.
3. `bal` / `bgezal $zero` is often a PC-anchor idiom, not a call; PIC computes `$gp` from `$t9`; `jalr
   $t9` convention. Do not create phantom functions from `bal`.
4. Immediates sign-extend (`addiu`, `lw/sw` offsets); `lui+addiu` vs `lui+ori` differ (upper+1
   compensation when low half >= `0x8000`). `0xffffxxxx` is not huge positive.
5. `lwl/lwr` (`swl/swr`) pairs = one unaligned access; merge before inferring field offsets.
6. `mult/div` uses implicit HI/LO via `mflo/mfhi`; signed vs unsigned matters; recognize magic-number
   division idioms.
7. No flags register: `slt/sltu` + `beq/bne`; do not project ARM flag intuition onto MIPS branches.
8. `$zero` is hardwired 0 (writes discarded); `move/nop/li/la` are pseudo-ops.
9. JZ4740 (MIPS32, LE) has no FPU: floats appear as soft-float library calls -> `RUNTIME`, not new logic.
   Confirm language ID/endianness from Ghidra; check for MIPS16/microMIPS before assuming MIPS32 encoding.
10. Inlining/outlining differences are the number-one false source of "missing/new body": search expected
    call sites before claiming `ARM-ONLY`/`MIPS-ONLY`.
11. `ra/gp/s0-s7` save patterns differ from ARM push/pop; frame-size differences alone are not deltas.
12. Both images are LE, but verify per program; never hand-decode instruction words with wrong byte order.

## Validation and portable impact

A3 verdicts on ARM doc claims: `CONFIRMED`, `CONTRADICTED`, or `NOT-OBSERVABLE` (inlined/absent).
Review every proposed ARM-ONLY/MIPS-ONLY for inlining/helper explanations and spot-check A2 writebacks
by re-decompiling.

A4 enumerates A320 LCD and platform services, maps them to `VID_impl`/`PlatformServices` contracts, and
produces a "do not port into core" list. Platform comparisons stay at interface level.

A5 records a full-suite baseline. Native-derived micro-test expectations come from ARM/MIPS data, never
current portable output. CONFIRMED shared-core errata require A0 approval, a minimal patch, and a
native-derived regression. Version deltas are documented only. Preserve the ARM-faithful baseline:
320x240, original LUTs, release-like logging.

Final portable dispositions use the existing `status/parity/` conventions: `matches`, `corrected`,
`original no-op`, `intentional portable safety difference`, or `unresolved`. `DOC-WRONG` marks a
documentation/Ghidra correction, not a portable disposition. Active documents do not get session
narratives or historical test counts. Matrix state links the recorded baseline.

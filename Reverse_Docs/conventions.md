# Documentation and parity-audit conventions

**Covers:** shared evidence, addressing, disposition, safety, table, and maintenance rules.
**Read when:** interpreting or updating any active reverse-engineering or parity document.
**Read instead:** subsystem documents for behavior; `status/validation_limits.md` for coverage limits.

## Evidence and authority

ARM disassembly is authoritative for original behavior. Ghidra decompilation is an analysis aid and
must be checked against instructions when types, arithmetic, calls, or control flow are ambiguous.
Shipped resources, walkthroughs, and portable output supply scenarios, not semantic authority. Source
code and tests remain the authoritative portable implementation.

Portable declarations, native RTTI/vtables, and Soft2D lineage can establish ownership, but an S2D
declaration alone is not evidence of a Soft3D API. Symbian shell/runtime/vendor code stays excluded
unless it has a portable platform contract. Game-specific and platform-specific facilities are not
promoted into reusable SDK APIs.

For each correction, update Ghidra names, prototypes, variables, types, comments, and tags as needed;
save and read back the program. Derive expected test values from ARM or native data, not from current
portable output. Link exact source symbols and test names rather than relying on line numbers alone.
Existing exact hashes may change only after the native evidence is explained.

## Native address convention

Addresses in the Symbian 3rd analysis are corrected `out.bin` offsets. The program reports image base
`0x8000`, but its corrected memory block and symbols resolve at native offsets. Do not add another
`0x8000` bias or rebase those offsets. When indexing the raw file corresponding to a rebased symbol,
subtract the memory base `0x8000`. Recheck symbol resolution when using a different import.

## Cross-binary ARM and A320 audit rules

ARM addresses are corrected `out.bin` offsets (image base `0x8000` already applied; never re-bias).
A320 addresses are Ghidra virtual addresses as loaded: `VA = 0x80a00000 + raw_file_offset`.
Correspondences use RTTI/vtables, strings/xrefs, resolved constants, call graphs, and switch shapes.
Semantic verdicts require normalized dual-instruction review with MIPS delay-slot and ABI handling.
`CONFIRMED` requires at least two independent anchors plus a semantic check. Certain DELTA/REWRITE
rows also require a pinpointed semantic delta and dual-side evidence. ONLY claims need absence proof.
PLATFORM and RUNTIME rows are excluded from core delta claims. Directions stay `unknown` without
independent chronology. Portable fixes use existing parity dispositions; version deltas are documented.

A `CONFIRMED` cross-binary row records correspondence confidence; `DELTA`, `REWRITE`, `SAME`,
`ABI-COSMETIC`, `PLATFORM`, `RUNTIME`, and `UNRESOLVED` are ledger body classes. Never conflate
`CONFIRMED` partial identity with a closed full-domain verdict, and keep `SPECULATIVE`, `PROBABLE`,
and `UNVERIFIED` markers verbatim on the rows they qualify.

## Dispositions

Every audited function or coherent inlined body gets one row with exactly one final disposition:

- **matches:** portable behavior agrees with native over the scoped inputs and side effects.
- **corrected:** a divergence was found and fixed; identify the fix commit and native-derived
  regression.
- **original no-op:** the native body is empty or an intentional shared empty implementation; keep
  it empty.
- **intentional portable safety difference:** valid native behavior is retained, while malformed
  input, host termination, bounds, allocation, ownership, or undefined behavior is deliberately
  guarded; state the observable boundary.
- **unresolved:** evidence is incomplete, behavior differs without a fix, or a hypothesis remains. A
  passing test cannot hide an unresolved row.

`pending` is allowed only as an initial workflow marker in the coverage matrix; it is **not** a final
function disposition. A function with several materially different branches may be split into multiple
rows. Original duplicate compiled bodies remain separate entries. Original empty methods are not filled
with invented behavior.

`DOC-WRONG` in a historical or parity row records a documentation/Ghidra correction, not an additional
portable-behavior disposition. More specific historical labels remain verbatim on their rows; do not
normalize them into a different disposition.

## Safety differences and UNVERIFIED

Preserve native update order, fixed-point overflow/truncation, timing, resource lifetime, save bytes,
and observable quirks unless a difference is explicitly documented as a portable safety or operability
correction. State the valid-input result and the exact malformed-input, host, ownership, allocation,
bounds, or undefined-behavior boundary. Never describe a host guard as an ARM match.

`unresolved` and **UNVERIFIED** remain open until the stated native evidence is captured. Never promote
them because a portable test passes, and never invent a native result for an imported runtime, external
buffer, uninitialized value, or unavailable binary. Each open item has one canonical parity or human
issue row; indexes link to that row rather than reinterpreting it.

## Closure and parity claims

Green automated tests do not close human-observed discrepancies. No human closure, continuous
new-game-to-ending completion, whole-game parity, exhaustive audiovisual parity, or all-extras claim is
implied by scoped audit completion. Human playthroughs supplement, rather than replace, auditing
portable code against ARM. See `status/validation_limits.md` for the detailed limits and
`status/human_validation.md` for the recorded human baseline and issue states.

The faithful configuration remains the compatibility baseline: 320×240 rendering, original lookup
tables, release-like disabled logging, and the disabled native debug console. New behavior, cheats,
assists, filters, and presentation changes must be opt-in and preferably live in the application or
platform layer.

## Table and row conventions

In ownership crosswalks, **E** means existing focused and real-resource/engine-frame coverage in the
owning subsystem. **X** means an explicit exclusion that needs no new consumer API. A combined **X / E**
excludes SDK promotion while retaining game-behavior coverage.

Parity files use this compact schema; native behavior lives in the linked owning subsystem document:

| ID | Native addr | Portable symbol/file | Disposition | Test/scenario | Open hypothesis | Evidence link |
|---|---|---|---|---|---|---|
| `PNN-...` | corrected native offset(s) and variant | exact portable owner and file | exact row disposition | native-derived test or real-frame scenario | safety boundary, unresolved hypothesis, or UNVERIFIED next step | fix/evidence and behavior link |

Cross-binary delta inventory tables use this compact schema:

| ID | ARM offset | A320 addr | Body | Delta summary | Evidence | Impact exception |
|---|---:|---:|---|---|---|---|
| stable `XBB-...` ID | corrected ARM offset or `—` per section rule | A320 VA or `—` per section rule | native body/method name verbatim | verbatim semantic difference summary | evidence anchors + short package ID | non-default portable impact verbatim, or `—` for default |

- **Table validity:** escape every literal `|` inside a cell as `\|`; keep stable row IDs and one line
  per row. Every row's cell count must equal its header's declared column count.
- **Constant columns and defaults:** a column with the same value in ≥ ~90% of rows becomes a stated
  section default, with non-default values kept verbatim in their rows. Fold only when the default
  statement provably covers exactly the rows that had that value (every other row states its exception);
  when coverage is ambiguous, keep the value verbatim and flag it for maintainer review. Direction and
  portable impact defaults name the value in backticks and keep the column or exception column explicit.
- **No intra-row or per-row scope repetition:** no cell may restate another cell of the same row.
  Scope rules, exclusion disclaimers, and absence-claim caveats are stated once per section, never
  repeated per row. Each affected row carries an explicit marker (such as `—` or a group/source tag)
  whose mapping to the section rule provably matches the original row set, and folding never removes
  `UNVERIFIED`, `SPECULATIVE`, `PROBABLE`, or absence caveats from the rows they qualify.

A coverage row can be complete only when every reachable function in its scope has a final entry,
uncalled and error branches are dispositioned, native-derived focused tests and real engine frames pass,
and no unresolved P0/P1 item remains. Static host-call counts and fixed episode frame budgets are not
dynamic branch coverage. Scoped row counts are not percentages of repository code or whole-game parity.

## Test-matrix reporting

`status/human_validation.md` owns the current reproduction baseline and test-matrix counts. Other
active documents say only “matrix state: see the recorded baseline” and link there. Historical counts
in `Archive/` are snapshots and must not be copied forward as current results.

## Documentation hygiene

Record current facts and evidence without adding a session narrative or retaining superseded
interpretations as parallel guidance. Keep current behavior, layouts, quirks, addresses, and safety
boundaries in the owning subsystem document. Keep audit deltas, exact dispositions, tests, and remaining
hypotheses in `status/parity/` rows. Keep per-session handoffs, censuses, Ghidra writeback logs, and
validation narratives in `Archive/sessions/` when they have independent historical value; otherwise use
Git history. Do not repeat save tokens, failed tool calls, clock-skew warnings, or other tool noise.

Each active file has a short scope header. Other documents link to a canonical fact with at most one
line of context instead of restating it. Remove superseded interpretations rather than retaining old
and new guidance together. Keep prose readable, tables valid, and active documents independent of
`Archive/` for current facts. Do not organize active technical facts primarily by session or stage.

## Size budgets and scope splits

Active reference and inventory files stay ≤ ~40 KiB. Exceeding ~40 KiB triggers a scope split by
subsystem or interface family with a thin index and a `Reverse_Docs/README.md` update; family files
state their own scope defaults so one file can be loaded alone. Thin index files stay ≤ ~10 KiB and
link to each family scope rather than repeating row claims or family descriptions.

## Evidence citations and ledger-backed views

- Cite evidence with short package IDs (such as `A3/B01_001_025`) resolved in one canonical evidence
  index table per directory, or with filename-labeled links for single evidence files. Evidence and
  package link labels must match their targets (target basename, or a package ID mapped to that target
  in the evidence index), never a generic `pkg` label unrelated to the destination.
- Only committed paths may serve as evidence in active documents or committed ledgers. Never cite
  local-only or uncommitted paths (such as `.agent_work/`) as evidence; commit the evidence packages
  and any ledger snapshot into the repository first and document any provenance-prefix mapping.
  Superseded handoff reports or frozen snapshots may be stored as evidence or archive snapshots, but
  active behavior facts must remain canonical in subsystem docs.
- A ledger-backed view declares its committed ledger snapshot as row source of truth, states that
  the Markdown is a curated view, and derives its stats line from that committed snapshot. Commit a
  snapshot or regenerate programmatically — never hand-maintain both the ledger and view counts.

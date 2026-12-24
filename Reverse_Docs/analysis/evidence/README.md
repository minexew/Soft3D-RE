# ARM/A320 cross-binary audit evidence snapshot

**Covers:** frozen evidence packages, disassembly/decompiler exports, validation worksheets, and historical audit records referenced by the ARM/A320 body-delta inventory and ledger snapshot.
**Read when:** following a package ID or `evidence_refs` entry from the curated inventory or ledger snapshot.
**Read instead:** `../arm_a320_body_delta_inventory.md` for the curated scope index and package-ID table.

These files are byte-verbatim copies of the local `.agent_work/` artifacts so active documentation
does not depend on uncommitted paths. The canonical 556-row ledger snapshot is
[`../arm_a320_ledger.jsonl`](../arm_a320_ledger.jsonl), copied byte-for-byte
(SHA-256 `af7cb7db8382dd50ed6eb204b938eb1041c969a453b2d94436ec030fded37c0a`) and declared the row source of truth for
inventory statistics. The Markdown inventory files are curated views and never override the ledger
snapshot for row membership or class counts.

## Provenance path mapping inside frozen records

Frozen JSON, JSONL, Markdown, log, and source files keep their original embedded strings verbatim,
including their original SHA-256 hashes and caller/provenance notes. Resolve those embedded strings
against committed files with this exact mapping:

- `.agent_work/ledger.jsonl` (or an absolute path ending in `/.agent_work/ledger.jsonl`) maps to
  [`../arm_a320_ledger.jsonl`](../arm_a320_ledger.jsonl) (`analysis/arm_a320_ledger.jsonl`).
  It is intentionally not duplicated at `evidence/ledger.jsonl`.
- Any other `.agent_work/<path>` string (including `/home/administrator/Repos/7Days/Soft3D-RE/.agent_work/<path>`)
  maps to `Reverse_Docs/analysis/evidence/<path>`, after normalizing `.` and `..` segments within
  `evidence/`. For links from files directly in `analysis/`, that relative target is `evidence/<path>`.

Every `.agent_work/...` file path embedded in the committed ledger snapshot or in a copied evidence
text file resolves to a file committed in this directory by this rule. Strings naming directories
or illustrative placeholders (such as `A3_XBB-NNN_...`) refer to paths inside this same tree. The
frozen `resume/manifest.json` script SHA-256 entries were verified against the byte-verbatim files
under `resume/scripts/`. Historical continuation prompts and logs under `resume/` and `reports/`
record past audit workflow; they are provenance records, not current behavior specifications.

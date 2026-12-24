# MIPS B02 part 1 writeback

Program: `/7days_a320.bin`. Operations were restricted to manifest-approved renames and plate/EOL comments.

- Applied targets: 25
- Skipped for review: 0
- Failed targets: 0
- Standalone renames plus plate comments: 10
- Inline/raw EOL comments: 15
- Raw no-function fallbacks: 5
- Fresh containing-function decompilations: 18
- Function creations: 0
- Conflicts: 0
- Readbacks passed: 25
- Save called once: True
- Save status: SAVED
- Final revision: `1797257219503:30aee2ce:2206`
- Preflight revision: `1797245716898:30aee2ce:2138`
- Function counts (preflight/pre-save/final): 2741/2741/2741
- Canonical image SHA-256: `040ef60443cf937f3bd73f403593251a25d91aeb0021df9be69faeaa86123234`
- Final unsaved changes: false

| ID | MIPS | Preflight | Edit | Readback | Save |
|---|---:|---|---|---|---|
| XBB-201 | `0x80a9ef14` | INLINE_OR_RAW | EOL | PASSED | SAVED |
| XBB-202 | `0x80a9ef20` | INLINE_OR_RAW | EOL | PASSED | SAVED |
| XBB-203 | `0x80a00630` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-204 | `0x80a00678` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-205 | `0x80a00b90` | NO_STANDALONE_FUNCTION | EOL | PASSED | SAVED |
| XBB-206 | `0x80a65350` | INLINE_OR_RAW | EOL | PASSED | SAVED |
| XBB-207 | `0x80ae1440` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-208 | `0x80ae5260` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-209 | `0x80a70c74` | INLINE_OR_RAW | EOL | PASSED | SAVED |
| XBB-210 | `0x80a4ab90` | INLINE_OR_RAW | EOL | PASSED | SAVED |
| XBB-211 | `0x80a4acc8` | INLINE_OR_RAW | EOL | PASSED | SAVED |
| XBB-212 | `0x80ae11f8` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-213 | `0x80a4b6f0` | INLINE_OR_RAW | EOL | PASSED | SAVED |
| XBB-214 | `0x80a4b6ec` | INLINE_OR_RAW | EOL | PASSED | SAVED |
| XBB-215 | `0x80a5dc04` | NO_STANDALONE_FUNCTION | EOL | PASSED | SAVED |
| XBB-216 | `0x80a5dc0c` | NO_STANDALONE_FUNCTION | EOL | PASSED | SAVED |
| XBB-217 | `0x80ae5bc8` | INLINE_OR_RAW | EOL | PASSED | SAVED |
| XBB-218 | `0x80a834f4` | INLINE_OR_RAW | EOL | PASSED | SAVED |
| XBB-219 | `0x80a221f4` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-220 | `0x80a226d8` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-221 | `0x80a5dad0` | NO_STANDALONE_FUNCTION | EOL | PASSED | SAVED |
| XBB-225 | `0x80a5db28` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-226 | `0x80a5dbfc` | NO_STANDALONE_FUNCTION | EOL | PASSED | SAVED |
| XBB-227 | `0x80a5dcc0` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-230 | `0x80a5de6c` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |

Machine-readable responses, comments, identities, body bounds, byte comparisons, decompilation caches, and tokens are in `mips_B02_part1_writeback.json` and `.agent_work/a320/writeback_B02_part1/`.

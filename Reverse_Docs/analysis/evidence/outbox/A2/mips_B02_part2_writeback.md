# MIPS B02 part 2 writeback

Program: `/7days_a320.bin`. Operations were restricted to manifest-approved renames and plate/EOL comments.

- Applied targets: 25
- Skipped for review: 0
- Failed targets: 0
- Standalone renames plus plate comments: 18
- Inline/raw EOL comments: 7
- Raw no-function fallbacks: 4
- Fresh containing-function decompilations: 21
- Function creations: 0
- Conflicts: 0
- Readbacks passed: 25
- Save called once: True
- Save status: SAVED
- Final revision: `1797257397957:30aee2ce:2286`
- Preflight revision: `1797257219503:30aee2ce:2206`
- Function counts (preflight/pre-save/final): 2741/2741/2741
- Canonical image SHA-256: `040ef60443cf937f3bd73f403593251a25d91aeb0021df9be69faeaa86123234`
- Final unsaved changes: false

| ID | MIPS | Preflight | Edit | Readback | Save |
|---|---:|---|---|---|---|
| XBB-231 | `0x80a5deb4` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-232 | `0x80a5e100` | NO_STANDALONE_FUNCTION | EOL | PASSED | SAVED |
| XBB-233 | `0x80a5e31c` | NO_STANDALONE_FUNCTION | EOL | PASSED | SAVED |
| XBB-234 | `0x80a5e4d0` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-238 | `0x80a5e9d8` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-239 | `0x80a5ea7c` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-240 | `0x80a5ef20` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-241 | `0x80a5efd4` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-242 | `0x80a5f04c` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-243 | `0x80a5de0c` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-245 | `0x80a5e854` | INLINE_OR_RAW | EOL | PASSED | SAVED |
| XBB-246 | `0x80a5f2ac` | INLINE_OR_RAW | EOL | PASSED | SAVED |
| XBB-247 | `0x80a5e624` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-248 | `0x80a5f1d8` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-249 | `0x80a5f3c4` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-250 | `0x80a65728` | INLINE_OR_RAW | EOL | PASSED | SAVED |
| XBB-251 | `0x80a5daec` | NO_STANDALONE_FUNCTION | EOL | PASSED | SAVED |
| XBB-252 | `0x80a5dd30` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-253 | `0x80a5de3c` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-254 | `0x80a5e874` | NO_STANDALONE_FUNCTION | EOL | PASSED | SAVED |
| XBB-255 | `0x80ae121c` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-256 | `0x80ae1288` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-257 | `0x80ae12d4` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-258 | `0x80a6e3a0` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-259 | `0x80a6e4c8` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |

Machine-readable responses, comments, identities, body bounds, byte comparisons, decompilation caches, and tokens are in `mips_B02_part2_writeback.json` and `.agent_work/a320/writeback_B02_part2/`.

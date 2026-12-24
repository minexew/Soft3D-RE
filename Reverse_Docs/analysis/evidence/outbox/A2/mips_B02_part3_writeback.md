# MIPS B02 part 3 writeback

Program: `/7days_a320.bin`. Operations were restricted to manifest-approved renames and plate/EOL comments.

- Applied targets: 16
- Skipped for review: 0
- Failed targets: 0
- Standalone renames plus plate comments: 15
- Inline/raw EOL comments: 1
- Raw no-function fallbacks: 1
- Fresh containing-function decompilations: 15
- Function creations: 0
- Conflicts: 0
- Readbacks passed: 16
- Save called once: True
- Save status: SAVED
- Final revision: `1797257493085:30aee2ce:2348`
- Preflight revision: `1797257397957:30aee2ce:2286`
- Function counts (preflight/pre-save/final): 2741/2741/2741
- Canonical image SHA-256: `040ef60443cf937f3bd73f403593251a25d91aeb0021df9be69faeaa86123234`
- Final unsaved changes: false

| ID | MIPS | Preflight | Edit | Readback | Save |
|---|---:|---|---|---|---|
| XBB-260 | `0x80a4ad24` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-261 | `0x80a4ad80` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-262 | `0x80a495ec` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-263 | `0x80a496e8` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-264 | `0x80a5db6c` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-265 | `0x80a5dbb0` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-266 | `0x80ae3510` | NO_STANDALONE_FUNCTION | EOL | PASSED | SAVED |
| XBB-267 | `0x80ae3578` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-268 | `0x80ae35e8` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-269 | `0x80ae367c` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-270 | `0x80ae3718` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-271 | `0x80ae37d0` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-272 | `0x80ae3898` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-273 | `0x80ae38dc` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-274 | `0x80a5f454` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |
| XBB-277 | `0x80a22478` | ELIGIBLE | RENAMED+PLATE | PASSED | SAVED |

Machine-readable responses, comments, identities, body bounds, byte comparisons, decompilation caches, and tokens are in `mips_B02_part3_writeback.json` and `.agent_work/a320/writeback_B02_part3/`.

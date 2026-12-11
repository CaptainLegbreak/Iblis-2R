# Status

Every address is a virtual address in the D2R build 95032 image (image base 0x0000000140000000). The grid and its key
are in the [README](README.md) and the [interactive grid](https://raw.githack.com/CaptainLegbreak/Iblis-2R/main/docs/index.html);
`python tools/board.py` prints the live queue.

| | |
|---|---|
| Functions | 57,209 (49,324 with unwind entries, 7,885 leaf functions: call targets, address-taken, or in a code pointer table) |
| Code bytes | 22,105,052 |
| Targets | 47,659 game functions |
| Library code (not a target) | 2,495: Microsoft runtime 965 by identity; FMOD, bgs-sdk, Botan, Granny, NVIDIA NGX, bsNetwork by source path |
| Missing (not a target) | 105 zero-filled code pages plus 10 shorter zero runs inside code; 442 functions lose bytes, 319 wholly gone (`build/missing.json`) |
| Arxan-protected (not a target) | 260 functions |
| Paired with an Iblis-Codex body | 89 (`build/codex_pairs.json`), 4 of them in missing pages |
| Source file known | 18 functions in 13 files (the retail build keeps almost no paths) |
| Verified | see the README key |

## First match

`UNITS_GetRoom` (0x14027EBF0, 102 bytes), from Iblis-Codex's 1.14d body: proves the toolchain, the flags, the retail
assert (`Source/Include/D2Assert.h`) and the way to reproduce LTCG's cross-file inlining. It is the setup self-test.

## Open questions for the owner

- The 105 missing pages: every page filled in later puts its functions back in the queue on the next
  `tools/survey.py` run; `build/missing.json` lists them page by page.

- Most functions have no name and no file. The richest source of names is pairing with Iblis-Codex; with the retail
  build's asserts gone, pairing has only strings and the call graph (89 pairs so far). Every verified function adds
  call-graph anchors, so `tools/codex_pairs.py` should be re-run as matches come in.
- LTCG may also have changed code in ways an `inline` helper cannot reproduce (cross-file constant propagation, a
  callee known not to return). Those show up as releases with the reason; collect them in docs/MATCHING_LESSONS.md.

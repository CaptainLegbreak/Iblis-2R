# Status

Every address is a virtual address in the D2R build 95032 image (image base 0x0000000140000000). The grid and its key
are in the [README](README.md) and the [interactive grid](https://raw.githack.com/CaptainLegbreak/Iblis-2R/main/docs/index.html);
`python tools/board.py` prints the live queue.

| | |
|---|---|
| Functions | 50,845 (49,324 with unwind entries, 1,521 leaf functions) |
| Code bytes | 22,105,052 |
| Targets | 47,918 game functions (20.0 MB) |
| Library code (not a target) | 2,499: Microsoft runtime 965 by identity; FMOD 548, bgs-sdk 399, Botan 337, Granny 236, NVIDIA NGX 21, bsNetwork 1 by source path |
| Arxan-protected (not a target) | 428 functions, 0.8 MB |
| Paired with an Iblis-Codex body | 89 (`build/codex_pairs.json`) |
| Source file known | 18 functions in 13 files (the retail build keeps almost no paths) |
| Verified | see the README key |

## First match

`UNITS_GetRoom` (0x14027EBF0, 102 bytes), from Iblis-Codex's 1.14d body: proves the toolchain, the flags, the retail
assert (`Source/Include/D2Assert.h`) and the way to reproduce LTCG's cross-file inlining. It is the setup self-test.

## Open questions for the owner

- Most functions have no name and no file. The richest source of names is pairing with Iblis-Codex; with the retail
  build's asserts gone, pairing has only strings and the call graph (89 pairs so far). Every verified function adds
  call-graph anchors, so `tools/codex_pairs.py` should be re-run as matches come in.
- LTCG may also have changed code in ways an `inline` helper cannot reproduce (cross-file constant propagation, a
  callee known not to return). Those show up as releases with the reason; collect them in docs/MATCHING_LESSONS.md.

# Status

Every address is a virtual address in the D2R build 95032 image (image base 0x0000000140000000). The grid and its key
are in the [README](README.md) and the [interactive grid](https://raw.githack.com/CaptainLegbreak/Iblis-2R/main/docs/index.html);
`python tools/board.py` prints the live queue.

| | |
|---|---|
| Functions | 57,146 (49,190 with unwind entries, 7,956 leaf functions: call targets, address-taken, or in a code pointer table) |
| Code bytes | 22,307,198 |
| Targets | 51,207 game functions |
| Library code (not a target) | 5,669: Microsoft runtime by identity; FMOD, bgs-sdk, Botan, Granny, NVIDIA NGX, bsNetwork, ICU, libcurl, libvpx and the prebuilt protobuf runtime by source path or published source |
| Missing (not a target) | 1 function grazes a residual zero run; the 105 previously zero-filled pages are now filled from a verified static decode of the retail `.text` (`build/missing.json`) |
| Arxan-protected (not a target) | 269 functions |
| Paired with an Iblis-Codex body | 1,624 (`build/codex_pairs.json`) |
| Source file known | 61 functions in 13 files (the retail build keeps almost no paths) |
| Verified | see the README key |

## First match

`UNITS_GetRoom` (0x14027EBF0, 102 bytes), from Iblis-Codex's 1.14d body: proves the toolchain, the flags, the retail
assert (`Source/Include/D2Assert.h`) and the way to reproduce LTCG's cross-file inlining. It is the setup self-test.

## Open questions for the owner

- The 105 missing pages are filled — a static decode of the retail `.text`, verified against the dump's resident
  pages (0 mismatches over 20.3 M bytes) and against 93847 (30 functions byte-identical) — and re-surveyed: 441
  functions returned, 440 of them targets. `build/missing.json` is now empty but for 1 function on a residual zero run.
  Image hash in `build/config.json` updated; lanes need the filled image. Re-run `tools/codex_pairs.py` and a full
  `tools/survey.py` (for the stub tree) when convenient.

- Most functions have no name and no file. The richest source of names is pairing with Iblis-Codex; with the retail
  build's asserts gone, pairing has only strings and the call graph (1,624 pairs so far). Every verified function adds
  call-graph anchors, so `tools/codex_pairs.py` should be re-run as matches come in.
- LTCG may also have changed code in ways an `inline` helper cannot reproduce (cross-file constant propagation, a
  callee known not to return). Those show up as releases with the reason; collect them in docs/MATCHING_LESSONS.md.

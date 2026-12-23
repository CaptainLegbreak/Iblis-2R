
## 2r-l38k (claude), 2026-12-23 21:31:46Z

# 0x1402E9510: DRLGPRESET_SpawnMapRivers (Codex 0x006663C0)

The D2R grid is {void* p0 (=0); int nWidth, nHeight, nFlags; U64* pCellsFlags (+0x18); int* pCellsRowOffsets (+0x20)}
as in verified 0x140301710; GetGridEntry is (cells + rows[y])[x]; AssignCellsOffsetsAndFlags writes pCellFlags[i] (the
parameter) in its loop; DRLGPRESET_SpawnRiver is inlined (__forceinline needed here) around 0x1402E92F0 (65 = object id).

Two blockers:
1. The first argument (the old pMemPool) of both callees 0x1402E92F0 and 0x1402E9390 is never set at any call site
   (LTCG dropped it): needs entries in build/ltcg_dropped_args.json (requested in docs/MATCHING_LESSONS.md, 2r-l38k).
2. LTCG knew 0x1402E9390 leaves the grid alone: the original reloads the cells pointer from a spill slot and reads
   nCellFlags[0] directly after each call, not through the grid. best.cpp reads through locals (labelled non-original)
   and gets the frame right; what is left is that ours keeps pDrlgMap->ptFile in a register where the original reloads it
   for SpawnRiver's nHeight, and pDrlgMap in rsi (original rdi).


## 2r-7a4c (claude), 2026-12-22 10:44:46Z

# 0x1400E7050 notes

Monster idle update: when GetTickCount64 passes +0x138, schedule the next idle 20 to 30 seconds out with the
unit seed (+0x28, low * 0x6AC690C5 + high, then % 10000 + 20000), set the frame from the stats (+0xEE), switch
to mode 3 (0x140075CF0) and refresh (0x1400E2A20); in a mode >= 3 past its frame count less 0x100, go back to
mode 0 with frame +0xE9; then 0x1401425C0; return false. candidate.cpp: 211 vs 212 bytes, and the only
difference is the delay arithmetic: our build folds the + 20000 into the remainder as (2 - q) * 10000 + x;
the original computes x - q * 10000 and then adds 20000 (lea). A limited-roll helper returning int did not stop
the folding; it looks like the modulo came from a separately compiled helper that LTCG inlined late.

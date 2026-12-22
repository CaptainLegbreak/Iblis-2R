
## 2r-8hy5 (claude), 2026-12-22 07:37:15Z

# 140EE5330 — register an object's callback on a registry's growable list

Best: 232 vs 286 (/home/claude/scripts/ee5330.py; candidate.cpp in work/). Logic and code match except layout:
- false when the registry has no target (0x38) or is disabled (0x40);
- grow when count (0x20) reaches capacity (0x24): needed = count + 1; new = needed + 8 (+ needed/2 unless needed is 0,
  with an overflow check) — written as explicit if/else this matches the original's blocks;
- Reallocate as in the matched 140EA6200 (hooks g_141DE7260 / g_141DE7278, align 8), but the free hook is called with
  the pointer only (no edx): cast to a one-argument function type;
- entry {object, &sub_140EE5450}, count + 1, return true.
Remaining: the original duplicates the `return true` epilogue after each free call (two extra copies, ~46 bytes) and
keeps needed in ecx (ours edx). Explicit returns on the free path didn't make MSVC duplicate them.

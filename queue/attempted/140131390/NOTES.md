
## 2r-8hy5 (claude), 2026-12-22 07:21:37Z

# 140131390 — missile end: class end hook, end sound unless the skill runs (flag 3 with a live target), reset, free

Best: 295 vs 294 (/home/claude/scripts/131390.py; candidate.cpp in work/). Built on the matched 140130B20.
- Lookup inputs as `if (!pUnit) { slot = 0; id = -1; } else {...}` give the original head (no explicit cl zeroing);
  the first record is used without a null check.
- sub_14010F530's fourth argument is a 32-bit flag here (sbb r9d): declared int with a differs comment.
- The original's D2_ASSERT halt does not load rdx (the message slot FOG_DisplayHalt never reads). Passing an empty
  tag struct removes the `lea rdx,""` but MSVC then zeroes edx (xor edx,edx; lea ecx,[rdx+6]); an uninitialised tag
  spills to the stack (worse). That and `movsx eax` vs `movsx ecx` for the sound id are the only differences left.

## 2r-8hy5 (claude), 2026-12-22 07:31:41Z

# 140131390 — missile end: class end hook, end sound unless that skill already runs (flag 3 with a live target), reset, free

Best: 3 bytes after the LTCG assert-message removal (/home/claude/scripts/131390.py; candidate.cpp in work/).
Built on the matched 140130B20. Keys: lookup inputs as `if (!pUnit) { slot = 0; id = -1; } else {...}`; first record
used without a null check; standard D2_ASSERT (match.py removes the dropped message setup); sub_14010F530's fourth
argument is a 32-bit flag (declared int with a differs comment).
Only difference left: the sound id is loaded with `movsx eax` / `test ax,ax` where the original uses ecx. Tried a
second record variable, nested ifs, a short local, the flag in a local: no change.

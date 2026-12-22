Solved in source, held by the checker (2r-m14k, 2026-12-22):
- The body of 0x1400DD730 in the unit as `static __declspec(noinline)` and a small `GetRecord(slot, id)` wrapper with the cast
  put the sound id in ecx, the last difference. The target then matches.
- What is left is that callee's own body: its D2_ASSERT also loads the message LTCG dropped, and match.py removes such setups
  only from the target, not from the unit's other bodies. So the unit reads DIFF on the callee, though both match on their own.
- Whether match.py should do so for the other bodies is the owner's call; I did not submit it.

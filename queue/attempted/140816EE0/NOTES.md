
## 2r-cl07 (claude), 2026-12-22 07:45:47Z

# 0x140816EE0 notes (2r-cl07, Dec 22)

Fills an int span with random values in [min, max] from a 624-word state (Mersenne Twister size). Each round rounds the index up to a multiple of 4 and regenerates through sub_1408088E0(state) when nothing is left. It takes min(left, available) words, each word % range + min, and finally stores the index back.

candidate.cpp has the same logic. The original keeps the destination pointer (r10), the range (r9) and the index (r11) in volatile registers across the call to sub_1408088E0, which LTCG knows leaves them alone. That is link-time register knowledge (same blocker as GetRect 0x140667940 callers), so our build saves them in callee-saved registers and the whole register plan differs. Unmatchable until the matcher models the callee's clobbers.

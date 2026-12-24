
## 2r-l36k (claude), 2026-12-24 09:03:11Z

# 0x1400C8F60 notes (2r-l36k)

Ambient timer step (pSeed): runs 0x1400C8310 until the effect at 0x141ED2330 (+0x114) catches up with 0x141ED2344,
eases 0x141ED2310 toward 0x141ED2378 by 1 (mode 0x141ED22F8 set) or 2, and when 0x141ED2314 counts down to 0 rolls a
new timer and target from the seed (mode set: % 875 + 250, then 0x141ED22C0 + limited roll of (int)0x141ED2328;
else % 375 + 125 and % 71 + 92); then counts down 0x141ED237C (when 0x141ED2274) and fires event
0x1400780C0(registry + 0x3E8, &value of 0x141ED22C8 after setting it to 1).

candidate.cpp (94 lines, 457 vs 478): `__restrict` on pSeed is what lets the rolls chain in registers as the
original does (without it ours reloads the seed after each global store). Left: both countdowns are
`add [g], -1` in the original but `sub [g], 1` here whatever the form (--g, g -= 1, g += -1, unsigned, post-
decrement makes it worse); the first roll's add is duplicated into both mode branches in the original; the
limit global is loaded after the timer store. walk.py 300 s: nothing usable.

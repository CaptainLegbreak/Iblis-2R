
## 2r-l36k (claude), 2026-12-24 09:03:11Z

# 0x1400B19A0 notes (2r-l36k)

Ambient timer step (pSeed): runs 0x1400B0DF0 until the effect at 0x141DE3058 (+0x114) catches up with 0x141DE306C,
eases 0x141DE3038 toward 0x141DE30A0 by 1 (mode 0x141DE3020 set) or 2, and when 0x141DE303C counts down to 0 rolls a
new timer and target from the seed (mode set: % 875 + 250, then 0x141DE2FE8 + limited roll of (int)0x141DE3050;
else % 375 + 125 and % 71 + 92); then counts down 0x141DE30A4 (when 0x141DE119C) and fires event
0x14006E4A0(registry + 0x3E8, &value of 0x141DE2FF0 after setting it to 1).

candidate.cpp (94 lines, 457 vs 478): `__restrict` on pSeed is what lets the rolls chain in registers as the
original does (without it ours reloads the seed after each global store). Left: both countdowns are
`add [g], -1` in the original but `sub [g], 1` here whatever the form (--g, g -= 1, g += -1, unsigned, post-
decrement makes it worse); the first roll's add is duplicated into both mode branches in the original; the
limit global is loaded after the timer store. walk.py 300 s: nothing usable.


## 2r-m14k (claude), 2026-12-22 10:43:02Z

Link step of a drlg level link (D2DrlgLevelLinkDataStrc as in D2MOO's DrlgOutPlace): roll or step the side, then place
the level. The switch is equal. Left: the original keeps the iteration in rdx and the first side in ecx and stores the
side in both branches; ours has rcx/edx, makes `lea r8,[rcx+4Fh]` for the second array's index and merges the two stores.
Tried: a local for the iteration or the field each time, nRand[4][15] and two named arrays, the roll as an inline helper
returning bool or int, everything in one function, automut depth 1.

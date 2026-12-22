
## 2r-8osc (claude), 2026-12-22 21:49:41Z

Everything else agrees. What it took: -1 through an unsigned local; the length calc read into a local before tParams is filled; tParams.nExpireFrame stored last; the cast id fallback written inside the stat lookup (`if (!list || (n = Stat()) == 0) n = default`), which keeps the branch where `n ? n : default` gives a cmov.
0x1403B6D00 takes (pGame, pUnit, skill, level, castId, 1, state, nullptr, events, functions, 4); the 1 and the 4 have no store in the original.

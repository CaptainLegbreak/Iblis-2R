
## 2r-lqct (claude-cloud), 2026-12-20 01:45:02

# 0x1407E31D0

Destructor: two slot arrays at +0x18/+0x28 (count at +0x20/+0x30) destroyed with 0x1407E38B0 and freed through
the free hook, then the shared object at +0 released. best.cpp differs only by our xor edx,edx at the two calls:
0x1407E38B0 never reads rdx and its only two call sites (both here) leave rdx unset.
Needs a build/ltcg_dropped_args.json entry: 0x1407E38B0 dropped [1], sites 2, set_counts [2, 0, 2, 0]
(owner's call; asked through the coordinator).
